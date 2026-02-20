#ifndef WMS_GETMAP_CONTROLLER_H
#define WMS_GETMAP_CONTROLLER_H

#include "httprequest.h"
#include "httpresponse.h"
#include "httprequesthandler.h"
#include <QByteArray>

using namespace stefanfrings;

extern QByteArray jsessionid;

class WMSGetMapController : public HttpRequestHandler {
    Q_OBJECT
    Q_DISABLE_COPY(WMSGetMapController)
public:

    /** Constructor */
    WMSGetMapController();

    /** Generates the response */
    void service(HttpRequest& request, HttpResponse& response);
};


#endif // WMS_GETMAP_CONTROLLER_H
