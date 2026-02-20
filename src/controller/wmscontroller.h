#ifndef WMSCONTROLLER_H
#define WMSCONTROLLER_H

#include "httprequest.h"
#include "httpresponse.h"
#include "httprequesthandler.h"

#include <QJsonObject>

using namespace stefanfrings;

/**
  This controller process queries to WMS service
*/

class WMSController : public HttpRequestHandler {
    Q_OBJECT
    Q_DISABLE_COPY(WMSController)
public:

    /** Constructor */
    WMSController(const QSettings *settings);

    /** Generates the response */
    void service(HttpRequest& request, HttpResponse& response);

private:
    void writeErrorXML(const QString &errorString, HttpResponse& response);
};

#endif // WMSCONTROLLER_H
