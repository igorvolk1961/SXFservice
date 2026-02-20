#include "wms_getmap_controller.h"
#include "serviceexceptionreport.h"
#include "wms_getmap_opertaion.h"
#include "layeraccesschecker.h"
#include "sxfutils.h"
#include "global.h"
#include <QHash>
#include <QList>
#include <QImage>
#include <QBuffer>
#include <QPair>
#include <QDateTime>
#include <QThread>
#include <unistd.h>

QHash<QString, int> crsProjCodeMapping;

pthread_mutex_t mutex_crs;

const int EMPTY_IMAGE_SIZE = 876;

WMSGetMapController::WMSGetMapController(){
    pthread_mutex_init(&mutex_crs, NULL);
    if (crsProjCodeMapping.isEmpty()) {
        crsProjCodeMapping["EPSG:3857"] = 8;
        crsProjCodeMapping["EPSG:3785"] = 8;
        crsProjCodeMapping["EPSG:102100"] = 8;
        crsProjCodeMapping["EPSG:102113"] = 8;
        crsProjCodeMapping["EPSG:41001"] = 8;
        crsProjCodeMapping["EPSG:54004"] = 8;
        crsProjCodeMapping["EPSG:900913"] = 8;
        crsProjCodeMapping["EPSG:20001"] = 1;
        crsProjCodeMapping["EPSG:20002"] = 1;
        crsProjCodeMapping["EPSG:20003"] = 1;
        crsProjCodeMapping["EPSG:20004"] = 1;
        crsProjCodeMapping["EPSG:20005"] = 1;
        crsProjCodeMapping["EPSG:20006"] = 1;
        crsProjCodeMapping["EPSG:20007"] = 1;
        crsProjCodeMapping["EPSG:20008"] = 1;
        crsProjCodeMapping["EPSG:20009"] = 1;
        crsProjCodeMapping["EPSG:20010"] = 1;
        crsProjCodeMapping["EPSG:20011"] = 1;
        crsProjCodeMapping["EPSG:20012"] = 1;
        crsProjCodeMapping["EPSG:20013"] = 1;
        crsProjCodeMapping["EPSG:20014"] = 1;
        crsProjCodeMapping["EPSG:20015"] = 1;
        crsProjCodeMapping["EPSG:20016"] = 1;
        crsProjCodeMapping["EPSG:20017"] = 1;
        crsProjCodeMapping["EPSG:20018"] = 1;
        crsProjCodeMapping["EPSG:20019"] = 1;
        crsProjCodeMapping["EPSG:20020"] = 1;
        crsProjCodeMapping["EPSG:20021"] = 1;
        crsProjCodeMapping["EPSG:20022"] = 1;
        crsProjCodeMapping["EPSG:20023"] = 1;
        crsProjCodeMapping["EPSG:20024"] = 1;
        crsProjCodeMapping["EPSG:20025"] = 1;
        crsProjCodeMapping["EPSG:20026"] = 1;
        crsProjCodeMapping["EPSG:20027"] = 1;
        crsProjCodeMapping["EPSG:20028"] = 1;
        crsProjCodeMapping["EPSG:20029"] = 1;
        crsProjCodeMapping["EPSG:20030"] = 1;
        crsProjCodeMapping["EPSG:20031"] = 1;
        crsProjCodeMapping["EPSG:20032"] = 1;
        crsProjCodeMapping["EPSG:20033"] = 1;
        crsProjCodeMapping["EPSG:20034"] = 1;
        crsProjCodeMapping["EPSG:20035"] = 1;
        crsProjCodeMapping["EPSG:20036"] = 1;
        crsProjCodeMapping["EPSG:20037"] = 1;
        crsProjCodeMapping["EPSG:20038"] = 1;
        crsProjCodeMapping["EPSG:20039"] = 1;
        crsProjCodeMapping["EPSG:20040"] = 1;
        crsProjCodeMapping["EPSG:20041"] = 1;
        crsProjCodeMapping["EPSG:20042"] = 1;
        crsProjCodeMapping["EPSG:20043"] = 1;
        crsProjCodeMapping["EPSG:20044"] = 1;
        crsProjCodeMapping["EPSG:20045"] = 1;
        crsProjCodeMapping["EPSG:20046"] = 1;
        crsProjCodeMapping["EPSG:20047"] = 1;
        crsProjCodeMapping["EPSG:20048"] = 1;
        crsProjCodeMapping["EPSG:20049"] = 1;
        crsProjCodeMapping["EPSG:20050"] = 1;
        crsProjCodeMapping["EPSG:20051"] = 1;
        crsProjCodeMapping["EPSG:20052"] = 1;
        crsProjCodeMapping["EPSG:20053"] = 1;
        crsProjCodeMapping["EPSG:20054"] = 1;
        crsProjCodeMapping["EPSG:20055"] = 1;
        crsProjCodeMapping["EPSG:20056"] = 1;
        crsProjCodeMapping["EPSG:20057"] = 1;
        crsProjCodeMapping["EPSG:20058"] = 1;
        crsProjCodeMapping["EPSG:20059"] = 1;
        crsProjCodeMapping["EPSG:20060"] = 1;
    }
    pthread_mutex_destroy(&mutex_crs);
}

void WMSGetMapController::service(HttpRequest& request, HttpResponse& response){
    debug("WMSGetMapController::service BEGIN");
    QByteArray version = request.getParameter("VERSION");
    QByteArray layers = request.getParameter("LAYERS");
    QByteArray styles = request.getParameter("STYLES");
    QByteArray crs = request.getParameter("CRS");
    QByteArray bbox_ba = request.getParameter("BBOX");
    QByteArray width_ba = request.getParameter("WIDTH");
    QByteArray height_ba = request.getParameter("HEIGHT");
    QByteArray format = request.getParameter("FORMAT");
//    QByteArray transparent = request.getParameter("TRANSPARENT");
//    QByteArray exceptions = request.getParameter("EXCEPTIONS");
//    QByteArray time = request.getParameter("TIME");
//    QByteArray elevation = request.getParameter("ELEVATION");


    QByteArray jsessionId = request.getParameter("NTI-SIUJSESSIONID");

    if(version.isEmpty()) {
        ServiceExceptionReport().write("Parameter VERSION is undefined", "", response);
        return;
    }
    if(layers.isEmpty()) {
        ServiceExceptionReport().write("Parameter LAYERS is undefined", "", response);
        return;
    }

//    if(styles.isEmpty()) {
//        ServiceExceptionReport().write("Parameter STYLES is undefined", "", response);
//        return;
//    }
    if(crs.isEmpty()) {
        ServiceExceptionReport().write("Parameter CRS is undefined", "", response);
        return;
    }
    if(bbox_ba.isEmpty()) {
        ServiceExceptionReport().write("Parameter BBOX is undefined", "", response);
        return;
    }
    if(width_ba.isEmpty()) {
        ServiceExceptionReport().write("Parameter WIDTH is undefined", "", response);
        return;
    }
    if(height_ba.isEmpty()) {
        ServiceExceptionReport().write("Parameter HEIGHT is undefined", "", response);
        return;
    }
    if(format.isEmpty()) {
        ServiceExceptionReport().write("Parameter FORMAT is undefined", "", response);
        return;
    }

    if (version != "1.3.0"){
        ServiceExceptionReport().write(QByteArray("Unsupported VERSION requested (").append(version).append(")"), "", response);
        return;
    }
    if (!crsProjCodeMapping.contains(crs)) {
        ServiceExceptionReport().write(QByteArray("Unsupported CRS requested (").append(crs).append(")"), "", response);
        return;
    }
    int projCode = crsProjCodeMapping[crs];
    QList<QByteArray> boxCoords = bbox_ba.split(',');
    if (boxCoords.size() != 4) {
        ServiceExceptionReport().write(QByteArray("Wrong BBOX value (").append(bbox_ba).append(")"), "", response);
        return;
    }
    bool ok0, ok1, ok2, ok3;
    double minX = boxCoords[0].trimmed().toDouble(&ok0);
    double minY = boxCoords[1].trimmed().toDouble(&ok1);
    double maxX = boxCoords[2].trimmed().toDouble(&ok2);
    double maxY = boxCoords[3].trimmed().toDouble(&ok3);
    if (!ok0 || !ok1 || !ok2 || !ok3) {
        ServiceExceptionReport().write(QByteArray("Wrong BBOX value (").append(bbox_ba).append(")"), "", response);
        return;
    }

    bool ok;
    int width = width_ba.toInt(&ok);
    if (!ok || (width <= 0.)) {
        ServiceExceptionReport().write(QByteArray("Wrong WIDTH value defined (").append(width_ba).append(")"), "", response);
        return;
    }
    int height = height_ba.toInt(&ok);
    if (!ok || (height <= 0.)) {
        ServiceExceptionReport().write(QByteArray("Wrong HEIGHT value defined (").append(height_ba).append(")"), "", response);
        return;
    }
    if (format.toUpper() != "IMAGE/PNG"){
        ServiceExceptionReport().write(QByteArray("Unsupported FORMAT requested (").append(format).append(")"), "", response);
        return;
    }
    int j = format.indexOf("/");
    format = format.mid(j + 1);

    LayerAccessChecker layerAccessChecker;
    QList<LayerFilePathRecord*> layerList;
    layerAccessChecker.checkLayerAccess(layers, jsessionId, layerList);

    int len = 0;
    QByteArray ba;
    int attempt;
    QImage image(width, height, QImage::Format_ARGB32);
    for (attempt = 0; attempt < g_draw_tile_attempt_count; ++attempt){

      WMSGetMapOperation op(projCode, minX, minY, maxX, maxY, width, height, format);
      for (int j = 0; j < layerList.size(); ++j) {
        op.process(layerList[j]->filePath, image);
      }

      QBuffer buffer;
      buffer.open(QIODevice::ReadWrite);
      image.save(&buffer, format);
      buffer.close();

      ba = buffer.data();
      len = ba.length();
      if (len > EMPTY_IMAGE_SIZE) {
          break;
      } else {
          QThread::msleep(g_draw_tile_attempt_timeout);
//          std::this_thread::sleep_for(std::chrono::milliseconds(g_draw_tile_attempt_timeout));
          continue;
      }
    }
    for (int j = 0; j < layerList.size(); ++j) {
      delete layerList[j];
    }

    qDebug("attempt=%d len=%d", attempt, len);
    response.setHeader("Content-Length", QByteArray::number(len));
    QByteArray contentType = "image/";
    contentType.append(format.toLower());
    response.setHeader("Content-Type", contentType);
    response.write(ba);
    debug("WMSGetMapController::service ");
}
