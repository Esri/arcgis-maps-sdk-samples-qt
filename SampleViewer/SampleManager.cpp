// [Legal]
// Copyright 2022 Esri.
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
// http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.
// [Legal]

#include "pch.hpp"

// ArcGIS Maps SDK headers
#include "ArcGISRuntimeEnvironment.h"
#include "Authentication/ArcGISCredentialStore.h"
#include "Authentication/AuthenticationManager.h"
#include "Authentication/NetworkCredentialStore.h"
#include "ErrorException.h"
#include "Portal.h"

// Qt headers
#include <QByteArray>
#include <QDebug>
#include <QDir>
#include <QDomElement>
#include <QDomNodeList>
#include <QFile>
#include <QFileInfo>
#include <QJsonDocument>
#include <QJsonObject>
#include <QKeyEvent>
#include <QNetworkProxy>
#include <QQmlEngine>
#include <QSet>
#include <QStandardPaths>
#include <QStringList>
#include <QTemporaryDir>
#include <QUrl>
#include <QVariant>
#include <QVariantList>
#include <QVariantMap>
#include <QWindow>

// STL headers
#include <NetworkRequestProgress.h>

// Other headers
#include "ArcGISQt_global.h" // for LOCALSERVER_SUPPORTED

// Platform specific headers
#ifdef Q_OS_ANDROID
#include <QJniObject>
#include <QCoreApplication>
#endif

// toolkit authentication support
#include "AuthenticatorController.h"
#include "OAuthUserConfigurationManager.h"

#include "ZipHelper.h"

#include "CategoryListModel.h"
#include "DataItem.h"
#include "DataItemListModel.h"
#include "DownloadsManager.h"
#include "Error.h"
#include "MapTypes.h"
#include "OfflineDataProjectsModel.h"
#include "PortalTypes.h"
#include "SampleCategory.h"
#include "Sample.h"
#include "SampleListModel.h"
#include "SampleManager.h"
#include "SampleManager_definitions.h"
#include "SourceCode.h"
#include "SourceCodeListModel.h"

#include <cstdlib>

using namespace Esri::ArcGISRuntime;

#ifdef LOCALSERVER_SUPPORTED
#include "LocalServer.h"
#endif // LOCALSERVER_SUPPORTED

// Forward declaration for file-scoped helper function
static QString homePath();

#define STRINGIZE(x) #x
#define QUOTE(x) STRINGIZE(x)

namespace
{
  // The API key is read from ARCGIS_API_KEY build environment variable but can be overwritten here
  QString apiKey = "";
} // namespace

SampleManager::SampleManager(QObject* parent) :
  QObject(parent),
  m_downloadsManager(new DownloadsManager(this)),
  m_categories(new CategoryListModel(this)),
  m_allSamples(new SampleListModel(this))
{
#ifdef LOCALSERVER_SUPPORTED
  createAndSetTempDirForLocalServer();
#endif // LOCALSERVER_SUPPORTED

  if (QNetworkInformation::loadBackendByFeatures(QNetworkInformation::Feature::Reachability))
  {
    if (QNetworkInformation* networkInfo = QNetworkInformation::instance())
    {
      connect(networkInfo, &QNetworkInformation::reachabilityChanged, this, &SampleManager::reachabilityChanged);
    }
  }

  // Initialize Portal for downloads
  m_portal = new Portal(QUrl("https://www.arcgis.com"), this);
  m_portal->load();

  // Initialize DownloadsManager with Portal and home path
  m_downloadsManager->initialize(m_portal, homePath());
}

SampleManager::~SampleManager() = default;

SampleListModel* SampleManager::samples() const
{
  return m_allSamples;
}

SampleListModel* SampleManager::featuredSamples() const
{
  return m_featuredSamples;
}

CategoryListModel* SampleManager::categories()
{
  return m_categories;
}

SampleManager::CurrentMode SampleManager::currentMode()
{
  return m_currentMode;
}

Sample* SampleManager::currentSample() const
{
  return m_currentSample;
}

SampleCategory* SampleManager::currentCategory() const
{
  return m_currentCategory;
}

QString SampleManager::currentSourceCode() const
{
  return m_currentSourceCode;
}

QUrl SampleManager::apiReferenceUrl() const
{
  return m_apiReferenecUrl;
}

QUrl SampleManager::qtSdkUrl() const
{
  return m_qtSdkUrl;
}

QUrl SampleManager::qtSamplesUrl() const
{
  return m_qtSamplesUrl;
}

DownloadsManager* SampleManager::downloadsManager() const
{
  return m_downloadsManager;
}

void SampleManager::init()
{
  // Install event filter so SampleManager::eventFilter() runs
  connect(qApp, &QGuiApplication::focusWindowChanged, this, [this](QWindow* window)
  {
    if (window)
    {
      window->installEventFilter(this);
    }
  });

  // If window is already focused
  if (QWindow* window = qApp->focusWindow())
  {
    window->installEventFilter(this);
  }

  m_featuredSamples = new SampleListModel(this);
  m_offlineDataSamples = new SampleListModel(this);

  // Offline data samples get populated when we buildCategoriesList
  buildCategoriesList();

  // Initialize favorites (must be after buildCategoriesList so m_allSamples is populated)
  initFavorites();

  // sort so downloads list is in ascending order
  m_offlineDataSamples->sortSamples();
  m_downloadsManager->setSamples(m_offlineDataSamples);

  emit sampleInitComplete();
}

void SampleManager::createAndSetTempDirForLocalServer()
{
#ifdef LOCALSERVER_SUPPORTED
  // create temp/data path
  QString localServerTempDir;
  // get tmp and home paths
  const QString tmpPath = QDir::tempPath();
  const QString homePath = QDir::homePath();

  // use whichever is shorter, temp or home path
  if (homePath.length() > tmpPath.length())
  {
    localServerTempDir = tmpPath + "/EsriQtTemp";
  }
  else
  {
    localServerTempDir = homePath + "/EsriQtTemp";
  }

  // create the directory
  m_tempDir = std::make_unique<QTemporaryDir>(localServerTempDir);

  // set the temp & app data path for the local server
  LocalServer::setTempDataPath(m_tempDir->path());
  LocalServer::setAppDataPath(m_tempDir->path());
#endif // LOCALSERVER_SUPPORTED
}

// Build the Categories List
void SampleManager::buildCategoriesList()
{
  const QDir dir(DIRNAMESAMPLES);
  QFile xmlFile(":/Samples/Categories.xml");

  // Go through the XML to find the sample categories
  if (xmlFile.exists())
  {
    xmlFile.open(QIODevice::ReadOnly);
    QDomDocument doc;
    doc.setContent(&xmlFile);
    const QDomNodeList fileList = doc.documentElement().elementsByTagName("category");

    for (int i = 0; i < fileList.count(); i++)
    {
      // The first node contains the name
      const QDomNode node = fileList.at(i).childNodes().at(0);
      const QString name = node.toElement().text();
      // The second node contains the display name
      const QDomNode nameNode = fileList.at(i).childNodes().at(1);
      const QString displayName = nameNode.toElement().text();
      appendCategoryToManager(createCategory(name, displayName, dir));
    }
  }
  else
  {
    qWarning() << "could not find Categories.xml";
  }

#ifdef LOCALSERVER_SUPPORTED
  if (LocalServer::isInstallValid())
  {
    appendCategoryToManager(createCategory("LocalServer", "Local Server", dir));
  }
#endif // LOCALSERVER_SUPPORTED
}

SampleCategory* SampleManager::createCategory(const QString& name, const QString& displayName, const QDir& dir)
{
  // get path
  QDir categoryDir(dir.filePath(name));
  QString path = "qrc" + categoryDir.path();
  // get thumbnail URL
  QString thumbnailUrl = "qrc" + dir.filePath(name + ".svg");
  // get background thumbnail URL
  QString backgroundThumbnailUrl = "qrc" + dir.filePath("BG_" + name + ".png");
  // get the samples in the category
  auto samples = buildSamplesList(categoryDir, "qrc");
  // make sure the category has samples in it
  if (samples->rowCount() == 0)
  {
    return nullptr;
  }
  // add to the list model
  return new SampleCategory(name, displayName, path, thumbnailUrl, backgroundThumbnailUrl, samples, this);
}

bool SampleManager::appendCategoryToManager(SampleCategory* category)
{
  if (nullptr != category)
  {
    m_categories->addCategory(category);
    const auto totalRows = category->samples()->rowCount();
    for (int i = 0; i < totalRows; ++i)
    {
      m_allSamples->addSample(category->samples()->at(i));

      // Maintain offline data list for downloads manager
      if (m_offlineDataSamples && category->samples()->at(i)->dataItems()->size() > 0)
      {
        m_offlineDataSamples->addSample(category->samples()->at(i));
      }
    }
    return true;
  }

  return false;
}

bool SampleManager::eventFilter(QObject* obj, QEvent* event)
{
  if (event->type() == QEvent::KeyRelease)
  {
    if (static_cast<QKeyEvent*>(event)->key() == Qt::Key_Back)
    {
      emit backPressed();
      return true;
    }
  }
  return QObject::eventFilter(obj, event);
}

// Build the Samples List
SampleListModel* SampleManager::buildSamplesList(const QDir& dir, const QString& prefix)
{
  const auto sampleList = dir.entryList(QDir::NoDotAndDotDot | QDir::Dirs, QDir::Name);

  auto samples = new SampleListModel(this);

  for (const auto& sample : sampleList)
  {
    QDir sampleDir(dir.filePath(sample));
    // Create a SourceCodeListModel
    auto codeFiles = new SourceCodeListModel(this);

    // Create a DataItemListModel
    auto dataItems = new DataItemListModel(this);

    // Obtain sample info from JSON
    auto sampleConfig = toVariantMap(readTextFile(sampleDir.filePath("sample.json")));
    auto name = sampleConfig.contains(PROPERTYNAME) ? sampleConfig.value(PROPERTYNAME).toString() : sample;

    // Get the name of the sample's QML source file from the README.metadata.json snippets section - often titled "SampleName.qml"
    // Sample snippets will list the primary C++ file name first (often SampleName.cpp) so it initially displays upon loading the sample in the ArcGIS Developer website
    // Sample snippets will list the QML source file name *last* to ensure consistent retrieval (rather than by a specific index)
    auto sourceFileName = sampleConfig.value(PROPERTYSOURCE).isValid() ? sampleConfig.value(PROPERTYSOURCE).toStringList().last() : "sample.qml";

    auto descriptionFileName = "README.md";
    auto thumbnailFileName = "screenshot.png";
    auto sourceFiles = sampleConfig.value(PROPERTYSOURCE);
    auto offlineDataItems = sampleConfig.value(PROPERTYDATAITEMS);

    // Set up sample info variables
    auto sampleName = name;
    auto samplePath = fileUrl(prefix, sampleDir.path());
    auto sampleSource = fileUrl(prefix, sampleDir.filePath(sourceFileName));
    auto sampleDescription = readTextFile(sampleDir.filePath(descriptionFileName));
    auto sampleThumbnailUrl = fileUrl(prefix, sampleDir.filePath(thumbnailFileName));

    // Construct path to sample screenshot and replace existing
    // * Note: This is done for the sampleviewer since it defaults to qrc:/qml/
    // * which is not where the sample screenshot is located
    auto sampleScreenshotReplacement = QString("![Image](%1/screenshot.png)").arg(samplePath.toString());
    sampleDescription.replace(QString("![](screenshot.png)"), sampleScreenshotReplacement);

    // Add source files to list model
    if (sourceFiles.isValid() && sourceFiles.toStringList().length() > 0)
    {
      const auto files = sourceFiles.toStringList();
      for (const auto& sourceFile : files)
      {
        codeFiles->addCodeFile(new SourceCode(sourceFile, readTextFile(sampleDir.filePath(sourceFile)), samplePath.toString(), this));
      }
    }

    // Add data Items to list model
    if (offlineDataItems.isValid() && offlineDataItems.toStringList().length() > 0)
    {
      const auto items = offlineDataItems.toList();
      for (const auto& dataItem : items)
      {
        auto itemId = dataItem.toMap()[PROPERTYITEMID].toString();
        auto path = dataItem.toMap()[PROPERTYPATH].toString();
        dataItems->addDataItem(new DataItem(itemId, path, this));
      }
    }

    // Create the sample
    Sample* newSample = new Sample(sampleName, samplePath, sampleSource, sampleDescription, codeFiles, sampleThumbnailUrl, dataItems, this);
    samples->addSample(newSample);

    // Add to featured samples list if necessary
    if (sampleConfig.contains(PROPERTYFEATURED) && sampleConfig.value(PROPERTYFEATURED).toBool())
    {
      m_featuredSamples->addSample(newSample);
      emit featuredSamplesChanged();
    }
  }

  return samples;
}

QVariantMap SampleManager::toVariantMap(const QString& json)
{
  auto jsonDocument = QJsonDocument::fromJson(json.toUtf8());

  if (jsonDocument.isObject())
  {
    return jsonDocument.object().toVariantMap();
  }
  else
  {
    return QVariantMap();
  }
}

QString SampleManager::readTextFile(const QString& filePath)
{
  QFile file(filePath);
  if (!file.exists())
  {
    return QString();
  }

  file.open(QIODevice::ReadOnly);
  auto data = file.readAll();
  file.close();

  return data;
}

QVariant SampleManager::fileUrl(const QString& scheme, const QString& path)
{
  return scheme.isEmpty() ? QUrl::fromLocalFile(path) : scheme + path;
}

void SampleManager::setCurrentMode(const CurrentMode& mode)
{
  m_currentMode = mode;
  emit currentModeChanged();
}

void SampleManager::cacheToolkitChallengeHandler()
{
  // Only cache the first instance of the challenge handler from the toolkit
  if (m_toolkitChallengeHandler == nullptr)
  {
    m_toolkitChallengeHandler = ArcGISRuntimeEnvironment::authenticationManager()->arcGISAuthenticationChallengeHandler();
  }
}

void SampleManager::setCurrentSample(Sample* sample)
{
  cacheToolkitChallengeHandler();
  m_currentSample = sample;

  if (currentSampleSupportsApiKey())
  {
    setCurrentApiKeyToMapsSDK();
  }
  else
  {
    unsetApiKeyFromMapsSDK();
  }

  emit currentSampleChanged();
}

bool SampleManager::currentSampleSupportsApiKey() const
{
  // NOTE - currently we know we cannot set an API Key for the
  // following samples since they use named user login instead.
  if (!m_currentSample)
  {
    return true;
  }

  const QString sampleName = m_currentSample->name().toString();
  return sampleName != "Create and save map" && sampleName != "Add items to portal" && sampleName != "Search for web map by keyword";
}

void SampleManager::setCurrentSample(const QVariant& sample)
{
  cacheToolkitChallengeHandler();
  if (sample.isValid())
  {
    auto samplePtr = qvariant_cast<Sample*>(sample);
    if (samplePtr != m_currentSample)
    {
      m_currentSample = samplePtr;
      emit currentSampleChanged();
    }
  }
}

void SampleManager::setCurrentCategory(SampleCategory* category)
{
  m_currentCategory = category;
  emit currentCategoryChanged();
}

void SampleManager::setCurrentApiKeyToMapsSDK()
{
  QString sampleApiKey = apiKey;

  if (sampleApiKey.isEmpty())
  {
#ifdef SAMPLE_VIEWER_API_KEY
    // If the API key identifier is defined in the respective .pro file it will be used here
    // Otherwise use the API key provided by the user at the top of this file
    sampleApiKey = QUOTE(SAMPLE_VIEWER_API_KEY);
#endif
  }

  if (sampleApiKey.isEmpty())
  {
    qWarning() << "This sample expects an API key to be set, but none was provided. Please provide an API key in SampleViewer/SampleManager.cpp";
  }
  // set apikey for the sample viewer
  ArcGISRuntimeEnvironment::setApiKey(sampleApiKey);
}

void SampleManager::unsetApiKeyFromMapsSDK()
{
  // empty string will "unset" the key
  ArcGISRuntimeEnvironment::setApiKey("");
}

bool SampleManager::showApiKeyOption() const
{
#ifdef SHOW_APIKEY_OPTION
  return QString(QUOTE(SHOW_APIKEY_OPTION)) == "true";
#else
  return false;
#endif
}

void SampleManager::setApiKey(const QString& enteredApiKey)
{
  if (apiKey == enteredApiKey)
  {
    return;
  }

  apiKey = enteredApiKey;

  if (currentSampleSupportsApiKey())
  {
    setCurrentApiKeyToMapsSDK();
  }
  else
  {
    unsetApiKeyFromMapsSDK();
  }
}

void SampleManager::resetAuthenticationState()
{
  // clear all credentials
  ArcGISRuntimeEnvironment::authenticationManager()->arcGISCredentialStore()->removeAll();
  auto removeAllFuture = ArcGISRuntimeEnvironment::authenticationManager()->networkCredentialStore()->removeAllAsync();
  Q_UNUSED(removeAllFuture)

  // and remove any oauth configurations
  Toolkit::OAuthUserConfigurationManager::clearConfigurations();

  if (m_toolkitChallengeHandler != nullptr)
  {
    // when sample changes, restore the original toolkit challenge handler
    ArcGISRuntimeEnvironment::authenticationManager()->setArcGISAuthenticationChallengeHandler(m_toolkitChallengeHandler);
  }

  if (auto* authController = Toolkit::AuthenticatorController::instance(); authController)
  {
    authController->cancelOutstandingChallenges();
  }
}

void SampleManager::moveToBackgroundAndroid()
{
#ifdef Q_OS_ANDROID
  QJniObject activity = QJniObject::callStaticObjectMethod("org/qtproject/qt/android/QtNative", "activity", "()Landroid/app/Activity;");
  activity.callMethod<jboolean>("moveTaskToBack", true);
#endif
}

bool SampleManager::dataItemsExists()
{
  // Sample has no data items, return true
  if (currentSample()->dataItems()->size() == 0)
  {
    return true;
  }

  for (auto dataItem : *currentSample()->dataItems())
  {
    if (!dataItem->exists())
    {
      return false;
    }
  }
  return true;
}

void SampleManager::downloadAllDataItems()
{
  m_downloadsManager->downloadAllDataItems();
}

void SampleManager::downloadDataItemsCurrentSample()
{
  m_downloadsManager->downloadDataItemsForSample(m_currentSample);
}

void SampleManager::cancelAllDownloads()
{
  m_downloadsManager->cancelAllDownloads();
}

static QString homePath()
{
  QString homePath;

#ifdef Q_OS_IOS
  homePath = QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation);
#else
  homePath = QStandardPaths::writableLocation(QStandardPaths::HomeLocation);
#endif

  return homePath;
}

SampleManager::Reachability SampleManager::reachability() const
{
  auto* instance = QNetworkInformation::instance();

  if (!instance)
  {
    return SampleManager::Reachability::ReachabilityUnknown;
  }
  switch (instance->reachability())
  {
    case QNetworkInformation::Reachability::Online:
      return SampleManager::Reachability::ReachabilityOnline;
    case QNetworkInformation::Reachability::Site:
      return SampleManager::Reachability::ReachabilitySite;
    case QNetworkInformation::Reachability::Local:
      return SampleManager::Reachability::ReachabilityLocal;
    case QNetworkInformation::Reachability::Disconnected:
      return SampleManager::Reachability::ReachabilityDisconnected;
    case QNetworkInformation::Reachability::Unknown:
    default:
      return SampleManager::Reachability::ReachabilityUnknown;
  };
}

bool SampleManager::deleteAllOfflineData()
{
  return m_downloadsManager->deleteAllOfflineData();
}

QString SampleManager::api() const
{
  return QStringLiteral("C++");
}

void SampleManager::setSourceCodeIndex(int i)
{
  if (m_currentSample)
  {
    m_currentSourceCode = m_currentSample->codeFiles()->get(i)->code();
  }
  else
  {
    m_currentSourceCode = "Sample Viewer Error.";
  }
  emit currentSourceCodeChanged();
}

void SampleManager::setupProxy(const QString& hostName, quint16 port, const QString& user, const QString& pw)
{
  QNetworkProxy proxy;
  proxy.setType(QNetworkProxy::HttpProxy);
  proxy.setHostName(hostName);
  proxy.setPort(port);
  proxy.setUser(user);
  proxy.setPassword(pw);
  QNetworkProxy::setApplicationProxy(proxy);
}

OfflineDataProjectsModel* SampleManager::getOfflineDataProjects()
{
  return m_downloadsManager->getOfflineDataProjects();
}

bool SampleManager::hasOfflineData(const QString& sampleName)
{
  return m_downloadsManager->hasOfflineData(sampleName);
}

bool SampleManager::hasAnyDataToDownload() const
{
  return m_downloadsManager->hasAnyDataToDownload();
}

bool SampleManager::hasAnyDataToDelete() const
{
  return m_downloadsManager->hasAnyDataToDelete();
}

bool SampleManager::deleteProjectOfflineData(const QString& sampleName)
{
  return m_downloadsManager->deleteProjectOfflineData(sampleName);
}

void SampleManager::downloadProjectData(const QString& sampleName)
{
  // Find the sample
  const SampleListModel* sampleList = samples();
  const int totalSamples = sampleList->size();

  for (int i = 0; i < totalSamples; ++i)
  {
    Sample* sample = sampleList->at(i);
    if (sample->name().toString() == sampleName)
    {
      m_downloadsManager->downloadDataItemsForSample(sample);
      return;
    }
  }
}

SampleListModel* SampleManager::favoriteSamples() const
{
  return m_favoriteSamples;
}

void SampleManager::initFavorites()
{
  m_favoriteSamples = new SampleListModel(this);

  // Restore favorites from QSettings
  QSettings settings;
  const QStringList favoriteNames = settings.value("favorites/samples").toStringList();

  for (const QString& favoriteName : favoriteNames)
  {
    for (Sample* sample : *m_allSamples)
    {
      if (sample->name().toString() == favoriteName)
      {
        m_favoriteSamples->addSample(sample);
        break;
      }
    }
  }

  if (m_favoriteSamples->size() > 0)
  {
    emit favoriteSamplesChanged();
  }
}

void SampleManager::saveSampleListToFavorites(const SampleListModel* samples)
{
  // Persist to QSettings
  QSettings settings;
  QStringList favoriteNames;
  for (const auto* favoriteSample : *samples)
  {
    favoriteNames.append(favoriteSample->name().toString());
  }
  settings.setValue("favorites/samples", favoriteNames);
}

void SampleManager::addSampleToFavorites(Sample* sample)
{
  if (m_favoriteSamples->containsSample(sample))
  {
    qWarning() << "Skipping addSampleToFavorites() - Sample" << sample->name() << " already exists in favorites";
    return;
  }
  m_favoriteSamples->addSample(sample);

  saveSampleListToFavorites(m_favoriteSamples);

  emit favoriteSamplesChanged();
}

void SampleManager::removeSampleFromFavorites(Sample* sample)
{
  if (!m_favoriteSamples->containsSample(sample))
  {
    qWarning() << "Skipping removeSampleFromFavorites() - Sample" << sample->name() << " does not exist in favorites";
    return;
  }
  m_favoriteSamples->removeSample(sample);

  saveSampleListToFavorites(m_favoriteSamples);

  emit favoriteSamplesChanged();
}

bool SampleManager::isFavorite(Sample* sample) const
{
  return m_favoriteSamples->containsSample(sample);
}
