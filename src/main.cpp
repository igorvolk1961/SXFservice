/**
  @file
  @author Stefan Frings
*/

#include <QCoreApplication>
#include <QDir>
#include "global.h"
#include "httplistener.h"
#include "requestmapper.h"
#include <curl/curl.h>

using namespace stefanfrings;

/** Search the configuration file */
QString searchConfigFile()
{
    QString binDir=QCoreApplication::applicationDirPath();
    QString appName=QCoreApplication::applicationName();
    QString fileName(appName+".ini");

    QStringList searchList;
    searchList.append(binDir);
    searchList.append(binDir+"/etc");
    searchList.append(binDir+"/../etc");
    searchList.append(binDir+"/../../etc"); // for development without shadow build
    searchList.append(binDir+"/../"+appName+"/etc"); // for development with shadow build
    searchList.append(binDir+"/../../"+appName+"/etc"); // for development with shadow build
    searchList.append(binDir+"/../../../"+appName+"/etc"); // for development with shadow build
    searchList.append(binDir+"/../../../../"+appName+"/etc"); // for development with shadow build
    searchList.append(binDir+"/../../../../../"+appName+"/etc"); // for development with shadow build
    searchList.append(QDir::rootPath()+"etc/QtWebAppGis");
    searchList.append(QDir::rootPath()+"etc/opt");

    foreach (QString dir, searchList)
    {
        QFile file(dir+"/"+fileName);
        if (file.exists())
        {
            // found
            fileName=QDir(file.fileName()).canonicalPath();
            qDebug("Using config file %s",qPrintable(fileName));
            return fileName;
        }
    }

    // not found
    foreach (QString dir, searchList)
    {
        qWarning("%s/%s not found",qPrintable(dir),qPrintable(fileName));
    }
    qFatal("Cannot find config file %s",qPrintable(fileName));
}


/**
  Entry point of the program.
*/
int main(int argc, char *argv[])
{
    QCoreApplication app(argc,argv);

    app.setApplicationName("SXFService");
    app.setOrganizationName("NTI");

    // Find the configuration file
    QString configFileName=searchConfigFile();

    // Configure logging into a file
    QSettings* logSettings=new QSettings(configFileName,QSettings::IniFormat,&app);
    logSettings->beginGroup("logging");
    FileLogger* logger=new FileLogger(logSettings,10000,&app);
    logger->installMsgHandler();

//    // Configure template loader and cache
//    QSettings* templateSettings=new QSettings(configFileName,QSettings::IniFormat,&app);
//    templateSettings->beginGroup("templates");
//    templateCache=new TemplateCache(templateSettings,&app);

//    // Configure session store
//    QSettings* sessionSettings=new QSettings(configFileName,QSettings::IniFormat,&app);
//    sessionSettings->beginGroup("sessions");
//    sessionStore=new HttpSessionStore(sessionSettings,&app);

    // Configure static file controller
    QSettings* fileSettings=new QSettings(configFileName,QSettings::IniFormat,&app);
    fileSettings->beginGroup("docroot");
    staticFileController=new StaticFileController(fileSettings,&app);

    QSettings* serviceSettings = new QSettings(configFileName,QSettings::IniFormat,&app);
    serviceSettings->beginGroup("service");
    RequestMapper* requestMapper = new RequestMapper(serviceSettings, &app);

    // Configure and start the TCP listener
    QSettings* listenerSettings = new QSettings(configFileName,QSettings::IniFormat,&app);
    listenerSettings->beginGroup("listener");
    HttpListener* listener = new HttpListener(listenerSettings, requestMapper, &app);
    // Start listening
    if (!listener->listen()){
        fprintf(stderr, "Application failed. Look log file");
        return 1;
    }

    CURLcode res = curl_global_init(CURL_GLOBAL_DEFAULT);
    /* Check for errors */
    if(res != CURLE_OK) {
      fprintf(stderr, "curl_global_init() failed: %s\n",
              curl_easy_strerror(res));
      return 1;
    }

    mapMessageEnable(false);

    qInfo("Application has started");
    app.exec();

    curl_global_cleanup();

    qInfo("Application has stopped");
}
