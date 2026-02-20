#ifndef SXFCONTROLLER_H
#define SXFCONTROLLER_H

#include "httprequest.h"
#include "httpresponse.h"
#include "httprequesthandler.h"

#include <QJsonObject>

#include "maptype.h"

using namespace stefanfrings;

/**
  This controller process queries to SXF service
*/

class SxfController : public HttpRequestHandler {
    Q_OBJECT
    Q_DISABLE_COPY(SxfController)
public:

    /** Constructor */
    SxfController(const QSettings *settings);

    /** Generates the response */
    void service(HttpRequest& request, HttpResponse& response);

private:
    void buildErrorMessage(const QString &errorString, QByteArray &outputBody);
    void init(const QJsonObject &input, QByteArray &outputBody);
    void sxfToMap(const QJsonObject &input, QByteArray &outputBody);
    void prepareRsw(const QJsonObject &input, QByteArray &outputBody);
    void prepareMtw(const QJsonObject &input, QByteArray &outputBody);
    void mapToMtw(const QJsonObject &input, QByteArray &outputBody);
    void closeMap(const QJsonObject &input, QByteArray &outputBody);
    void closeLayer(QByteArray &layer, QByteArray &jsessionId);
    void getInfoSxf(const QJsonObject &input, QByteArray &outputBody);

    void loadGisLib();
    void saveLayerInfo(HMAP hmap, QByteArray &layerName,
                       QByteArray& sxfFilePath,
                       bool transformed);
    void copyLayerInfo(QByteArray &baseLayerName,
                       QByteArray &layerName, long int epsg);
};

#endif // SXFCONTROLLER_H
