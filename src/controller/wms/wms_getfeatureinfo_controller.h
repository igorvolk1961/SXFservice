#ifndef WMS_GETFEATUREINFO_CONTROLLER_H
#define WMS_GETFEATUREINFO_CONTROLLER_H

#include "httprequest.h"
#include "httpresponse.h"
#include "httprequesthandler.h"

using namespace stefanfrings;

class WMSGetFeatureInfoController : public HttpRequestHandler {
    Q_OBJECT
    Q_DISABLE_COPY(WMSGetFeatureInfoController)
public:

    /** Constructor */
    WMSGetFeatureInfoController();

    /** Generates the response */
    void service(HttpRequest& request, HttpResponse& response);
};

#endif // WMS_GETFEATUREINFO_CONTROLLER_H
