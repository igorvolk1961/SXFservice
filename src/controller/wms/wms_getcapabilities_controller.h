#ifndef WMS_GETCAPABILITIES_CONTROLLER_H
#define WMS_GETCAPABILITIES_CONTROLLER_H

#include "httprequest.h"
#include "httpresponse.h"
#include "httprequesthandler.h"

using namespace stefanfrings;

class WMSGetCapabilitiesController : public HttpRequestHandler {
    Q_OBJECT
    Q_DISABLE_COPY(WMSGetCapabilitiesController)
public:

    /** Constructor */
    WMSGetCapabilitiesController(QByteArray host);

    /** Generates the response */
    void service(HttpRequest& request, HttpResponse& response);
private:
    QByteArray host;
};

#endif // WMS_GETCAPABILITIES_CONTROLLER_H
