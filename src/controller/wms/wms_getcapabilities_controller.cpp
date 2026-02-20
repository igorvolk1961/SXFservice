#include "wms_getcapabilities_controller.h"
#include "wms_getcapabilities_operation.h"
#include "serviceexceptionreport.h"
#include "layeraccesschecker.h"

#include <QtXml>

WMSGetCapabilitiesController::WMSGetCapabilitiesController(QByteArray host){
  this->host = host;
}

void WMSGetCapabilitiesController::service(HttpRequest& request, HttpResponse& response){
    QByteArray version = request.getParameter("VERSION");

    if(version.isEmpty()) {
        ServiceExceptionReport().write("Parameter VERSION is undefined", "", response);
        return;
    }
    if (version != "1.3.0"){
        ServiceExceptionReport().write(QByteArray("Unsupported VERSION requested (").append(version).append(")"), "", response);
        return;
    }

    QByteArray jsessionId = request.getParameter("NTI-SIUJSESSIONID");
    QByteArray layers = request.getParameter("NTI-LAYERS");

    QList<LayerFilePathRecord*> layerList;

    QDomDocument doc;
    if (!jsessionId.isEmpty() &&
        !layers.isEmpty()){
        LayerAccessChecker layerAccessChecker;
        layerAccessChecker.checkLayerAccess(layers, jsessionId, layerList);

        WMSGetCapabilitiesOperation op(&doc, layerList);
        op.process(host, false);
    } else { // при публикации слоя (предполагается, что только-что выполнен sxfToMap и параметры слоя сохранены в g_layer_sxfinfo_map)
        // TODO на всякий случай проверить g_layer_sxfinfo_map и, если слоя там нет, вызвать sxfToMap (но для этого нужно где-то взять sxfPath и rscPath)
        WMSGetCapabilitiesOperation op(&doc);
        op.process(host, false);
    }
    for (int j = 0; j < layerList.size(); ++j){
        delete layerList[j];
    }

    QByteArray outputBody;
    outputBody.append("<?xml version='1.0' encoding=\"UTF-8\"?>\n");
    outputBody.append(doc.toByteArray(2));

    response.setHeader("Content-Type", "application/xml");
    response.write(outputBody);
}
