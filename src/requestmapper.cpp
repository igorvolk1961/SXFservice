/**
  @file
  @author Stefan Frings
*/

#include <QCoreApplication>
#include "global.h"
#include "requestmapper.h"
#include "filelogger.h"
#include "staticfilecontroller.h"
#include "controller/dumpcontroller.h"
#include "controller/sxfcontroller.h"
#include "controller/wmscontroller.h"
//#include "controller/fileuploadcontroller.h"
//#include "controller/sessioncontroller.h"

#include "myexception.h"
#include <sys/time.h>
#include <sys/resource.h>
#include <errno.h>
#include <string.h>

RequestMapper::RequestMapper(const QSettings *settings, QObject* parent)
    :HttpRequestHandler(parent)
{
    qDebug("RequestMapper: cre1ated");

    this->settings = settings;

    QString layersServiceUrl = settings->value("layersServiceUrl", "http://127.0.0.1:8080/siu-star/services/map/layers/sources").toString();
    g_layersServiceUrl.clear();
    g_layersServiceUrl.append(layersServiceUrl);

    QString ca_cert_path = settings->value("ca_cert_path", "").toString();
    g_ca_cert_path.clear();
    g_ca_cert_path.append(ca_cert_path);

    g_ssl_verify_peer = settings->value("ssl_verify_peer", 1).toLongLong();
    g_ssl_verify_host = settings->value("ssl_verify_host", 1).toLongLong();


    int nofile = settings->value("nofile", "2048").toInt();
    rlimit rlim;
    rlim.rlim_max = nofile;
    rlim.rlim_cur = nofile;
    if (setrlimit(RLIMIT_NOFILE, &rlim)) {
        char* err = strerror(errno);
        throw MyException(qPrintable(QString("Error in RequestMapper : %1").arg(err)));
    }


    g_siuAnswerTimeout = settings->value("siuAnswerTimeout", "1000").toInt();
    g_draw_tile_attempt_count = settings->value("draw_tile_attempt_count", "10").toInt();
    g_draw_tile_attempt_timeout = settings->value("draw_tile_attempt_timeout", "100").toInt();

    g_layer_filepath_lifetime = settings->value("access_lifetime", "300").toInt();
    g_layer_sxfinfo_lifetime = settings->value("sxfinfo_lifetime", "5").toInt();
    g_filePath_hmap_lifetime = settings->value("hmap_lifetime", "1800").toInt();

    QString gisLibraryDirPath = settings->value("gisLibraryDirPath","/usr/local/GISCore-9.20.0/lib").toString();
    map = new MapImpl(gisLibraryDirPath);

    map->init();
}


RequestMapper::~RequestMapper()
{
    qDebug("RequestMapper: deleted");
}


void RequestMapper::service(HttpRequest& request, HttpResponse& response)
{
    QByteArray path=request.getPath();
    qDebug("RequestMapper: path=%s",path.data());

    // For the following pathes, each request gets its own new instance of the related controller.

    if (path.startsWith("/dump"))
    {
        DumpController().service(request, response);
    } else
    if (path.startsWith("/sxf")){
        SxfController(settings).service(request, response);
    } else
    if (path.startsWith("/wms")){
        WMSController(settings).service(request, response);
    }

//    else if (path.startsWith("/file"))
//    {
//        FileUploadController().service(request, response);
//    }

//    else if (path.startsWith("/session"))
//    {
//        SessionController().service(request, response);
//    }

    // All other pathes are mapped to the static file controller.
    // In this case, a single instance is used for multiple requests.
    else
    {
        staticFileController->service(request, response);
    }

    qDebug("RequestMapper: finished request");

    // Clear the log buffer
    if (logger)
    {
       logger->clear();
    }
}
