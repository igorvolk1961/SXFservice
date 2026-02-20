#include "wmscontroller.h"
#include "wms/wms_getcapabilities_controller.h"
#include "wms/wms_getmap_controller.h"
#include "wms/wms_getfeatureinfo_controller.h"
#include "global.h"
#include <QDebug>
#include "myexception.h"
#include "serviceexceptionreport.h"

//#include "gisapi.h"

pthread_mutex_t mutex1;

WMSController::WMSController(const QSettings */*settings*/){

}

/** Generates the response */
void WMSController::service(HttpRequest& httpRequest, HttpResponse& httpResponse){
    try {
      try {
        QByteArray service = httpRequest.getParameter("SERVICE");
        QByteArray request = httpRequest.getParameter("REQUEST");
        if (service.isEmpty()) {
            throw MyException("SERVICE parameter is undefined");
        } else
        if (service.toUpper() != "WMS") {
            throw MyException("SERVICE parameter has wrong value");
        } else
        if (request.isEmpty()) {
            throw MyException("REQUEST parameter is undefined");
        } else
        if (request.toUpper() == "GETCAPABILITIES") {
            QByteArray host = httpRequest.getHeader("host");
            WMSGetCapabilitiesController(host).service(httpRequest, httpResponse);
        } else
        if (request.toUpper() == "GETMAP") {
            WMSGetMapController().service(httpRequest, httpResponse);
        } else
        if (request.toUpper() == "GETFEATUREINFO") {
            WMSGetFeatureInfoController().service(httpRequest, httpResponse);
        } else {
            throw MyException("Unsupported REQUEST");
        }
      } catch (MyException e) {
            throw MyException(e.d);
      } catch (const char* message) {
              throw MyException(message);
      } catch (...) {
            throw MyException("Unknown exception in WMSController");
      }
    } catch(MyException myException) {
         ServiceExceptionReport().write(myException.d, "", httpResponse);
    }
}

