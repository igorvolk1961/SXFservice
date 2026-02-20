#include "wms_getcapabilities_operation.h"
#include "global.h"
#include "sxfinforecord.h"
#include "sxfinfo.h"
#include "sxfutils.h"
#include <math.h>

#include <QtXml>
#include <QFile>
#include <QTextStream>
#include <QStringList>
#include <QTextCodec>

WMSGetCapabilitiesOperation::WMSGetCapabilitiesOperation(QDomDocument* doc, QList<LayerFilePathRecord*> &layerList)
{
    this->doc = doc;
    this->layerList = layerList;
}

WMSGetCapabilitiesOperation::WMSGetCapabilitiesOperation(QDomDocument* doc)
{
    this->doc = doc;
}

WMSGetCapabilitiesOperation::~WMSGetCapabilitiesOperation()
{
}

void WMSGetCapabilitiesOperation::process(QByteArray host, bool full)
{
    QDomElement root = doc->createElement("WMS_Capabilities");
    doc->appendChild(root);

    root.setAttribute("version","1.3.0");
    root.setAttribute("xmlns","http://www.opengis.net/wms");
    root.setAttribute("xmlns:xlink", "http://www.w3.org/1999/xlink");
    root.setAttribute("xmlns:xsi","http://www.w3.org/2001/XMLSchema-instance");
    root.setAttribute("xsi:schemaLocation",
                      "http://www.opengis.net/wms "
                      "http://schemas.opengis.net/wms/1.3.0/capabilities_1_2_0.xsd");

    if (full) {
      buildServiceInfo(root);
    }
    buildCapabilityInfo(root, host);
}

void WMSGetCapabilitiesOperation::buildServiceInfo(QDomElement &root)
{
      QDomElement service = doc->createElement("Service");
      root.appendChild(service);

      QDomElement element;
      QDomText text;

      element = doc->createElement("Name");
      service.appendChild(element);
      text = doc->createTextNode("WMS");
      element.appendChild(text);

      element = doc->createElement("Title");
      service.appendChild(element);
      text = doc->createTextNode("IST_IGIS_Server");
      element.appendChild(text);

      element = doc->createElement("Abstract");
      service.appendChild(element);
      QString abstract = "WMS-сервис, обеспечивающий доступ к картографической информации, "
                         "предоставляемой СИУ";
      text = doc->createTextNode(abstract.toUtf8());
      element.appendChild(text);

      element = doc->createElement("KeywordList");
      service.appendChild(element);
      do {
          QDomElement element1;

          element1 = doc->createElement("Keyword");
          element.appendChild(element1);
          text = doc->createTextNode(QString("СИУ").toUtf8());
          element1.appendChild(text);

          element1 = doc->createElement("Keyword");
          element.appendChild(element1);
          text = doc->createTextNode(QString("SXF").toUtf8());
          element1.appendChild(text);
      }while(0);

      element = doc->createElement("OnLineResource");
      service.appendChild(element);

      element = doc->createElement("ContactInformation");
      service.appendChild(element);
      do {
          QDomElement element1;
          element1 = doc->createElement("ContactPersonPrimary");
          element.appendChild(element1);
          do {
              QDomElement element2;

              element2 = doc->createElement("ContactPerson");
              element1.appendChild(element2);
              text = doc->createTextNode("none");
              element2.appendChild(text);

              element2 = doc->createElement("ContactOrganization");
              element1.appendChild(element2);
              text = doc->createTextNode("none");
              element2.appendChild(text);
          }while(0);

          element1 = doc->createElement("ContactPosition");
          element.appendChild(element1);
          text = doc->createTextNode("none");
          element1.appendChild(text);

          element1 = doc->createElement("ContactAddress");
          element.appendChild(element1);
          do {
              QDomElement element2;

              element2 = doc->createElement("AddressType");
              element1.appendChild(element2);
              text = doc->createTextNode("postal");
              element2.appendChild(text);

              element2 = doc->createElement("Address");
              element1.appendChild(element2);
              text = doc->createTextNode("none");
              element2.appendChild(text);

              element2 = doc->createElement("City");
              element1.appendChild(element2);
              text = doc->createTextNode("none");
              element2.appendChild(text);

              element2 = doc->createElement("StateOrProvince");
              element1.appendChild(element2);
              text = doc->createTextNode("none");
              element2.appendChild(text);

              element2 = doc->createElement("PostCode");
              element1.appendChild(element2);
              text = doc->createTextNode("none");
              element2.appendChild(text);

              element2 = doc->createElement("Country");
              element1.appendChild(element2);
              text = doc->createTextNode("Russion Federation");
              element2.appendChild(text);
          }while(0);

          element1 = doc->createElement("ContactVoiceTelephone");
          element.appendChild(element1);
          text = doc->createTextNode("none");
          element1.appendChild(text);

          element1 = doc->createElement("ContactElectronicMailAddress");
          element.appendChild(element1);
          text = doc->createTextNode("none");
          element1.appendChild(text);
      } while(0);

      element = doc->createElement("Fees");
      service.appendChild(element);
      text = doc->createTextNode("none");
      element.appendChild(text);

      element = doc->createElement("AccessConstrains");
      service.appendChild(element);
      text = doc->createTextNode("none");
      element.appendChild(text);

      element = doc->createElement("LayerLimit");
      service.appendChild(element);
      text = doc->createTextNode("16");
      element.appendChild(text);

      element = doc->createElement("MaxWidth");
      service.appendChild(element);
      text = doc->createTextNode("1024");
      element.appendChild(text);

      element = doc->createElement("MaxHeight");
      service.appendChild(element);
      text = doc->createTextNode("1024");
      element.appendChild(text);
}

void WMSGetCapabilitiesOperation::buildCapabilityInfo(QDomElement &root, QByteArray host)
{
      QDomElement cpapbility = doc->createElement("Capability");
      root.appendChild(cpapbility);
      QDomText text;

      QByteArray href_ba;
      href_ba.append("http://");
      href_ba.append(host);
      href_ba.append("/wms/?");
      QString href = QString(href_ba);
      do {
            QDomElement request = doc->createElement("Request");
            cpapbility.appendChild(request);
            do {
            QDomElement element1;

            element1 = doc->createElement("GetCapabilities");
            request.appendChild(element1);
            do {
              QDomElement element2;

              element2 = doc->createElement("Format");
              element1.appendChild(element2);
              text = doc->createTextNode("text/xml");
              element2.appendChild(text);

              element2 = doc->createElement("DCPType");
              element1.appendChild(element2);
              do {
                QDomElement element3;
                element3 = doc->createElement("HTTP");
                element2.appendChild(element3);
                do {
                  QDomElement element4;
                  element4 = doc->createElement("GET"); // POST
                  element3.appendChild(element4);
                  do {
                    QDomElement element5;
                    element5 = doc->createElement("OnlineResource");
                    element4.appendChild(element5);
                    element5.setAttribute("xmlns:xlink", "http://www.w3.org/1999/xlink");
                    element5.setAttribute("xlink:type", "simple");
                    element5.setAttribute("xlink:href", href);
                  } while(0);
                } while(0);
              } while(0);
            } while(0);

            element1 = doc->createElement("GetMap");
            request.appendChild(element1);
            do {
              QDomElement element2;

              element2 = doc->createElement("Format");
              element1.appendChild(element2);
              text = doc->createTextNode("image/png");
              element2.appendChild(text);

              element2 = doc->createElement("DCPType");
              element1.appendChild(element2);
              do {
                QDomElement element3;
                element3 = doc->createElement("HTTP");
                element2.appendChild(element3);
                do {
                  QDomElement element4;
                  element4 = doc->createElement("GET"); // POST
                  element3.appendChild(element4);
                  do {
                    QDomElement element5;
                    element5 = doc->createElement("OnlineResource");
                    element4.appendChild(element5);
                    element5.setAttribute("xmlns:xlink", "http://www.w3.org/1999/xlink");
                    element5.setAttribute("xlink:type", "simple");
                    element5.setAttribute("xlink:href", href);
                  } while(0);
                } while(0);
              } while(0);
            } while(0);

            } while(0);

            QDomElement exception = doc->createElement("Exception");
            cpapbility.appendChild(exception);
            do {
            QDomElement element1;

            element1 = doc->createElement("Format");
            exception.appendChild(element1);
            text = doc->createTextNode("XML"); // INIMAGE // BLANK
            element1.appendChild(text);
            } while(0);

          QDomElement rootLayer = doc->createElement("Layer");
          cpapbility.appendChild(rootLayer);

          do {
            QDomElement layer;

            layer = doc->createElement("Title");
            rootLayer.appendChild(layer);

//            layer = doc->createElement("Name");
//            rootLayer.appendChild(layer);
//            text = doc->createTextNode("Layer1");
//            layer.appendChild(text);

          }while(0);

          if (layerList.isEmpty()) {  // Здесь должны быть только что опубликованные слои
            pthread_mutex_init(&g_mutex_sxfinfo, NULL);
            QHashIterator<QByteArray, SxfInfoRecord*> it(g_layer_sxfinfo_map);
            while (it.hasNext()) {
               it.next();
               QByteArray layerName = it.key();
               SxfInfoRecord* sxfInfoRecord = it.value();
               buildLayerInfo(rootLayer, layerName,
                              sxfInfoRecord->getSheetReg(false),
                              sxfInfoRecord->getMapReg(),
                              sxfInfoRecord->getEPSG());
            }
            pthread_mutex_destroy(&g_mutex_sxfinfo);
          } else {
              for (int j = 0; j < layerList.size(); ++j){
                 LayerFilePathRecord* record = layerList.at(j);
                 QByteArray layerName = record->layerName;
                 pthread_mutex_init(&g_mutex_sxfinfo, NULL);
                 SxfInfoRecord* sxfInfoRecord;
                 if (g_layer_sxfinfo_map.contains(layerName)) {
                     sxfInfoRecord = g_layer_sxfinfo_map[layerName];
                     pthread_mutex_destroy(&g_mutex_sxfinfo);
                 } else {
                     pthread_mutex_destroy(&g_mutex_sxfinfo);
                     QByteArray sourceFilePath = record->sourceFilePath;
                     bool transformed = !layerName.contains("original");
                     SxfInfo sxfInfo(sourceFilePath);
                     sxfInfoRecord = new SxfInfoRecord();
                     sxfInfo.getPassport(0, sxfInfoRecord, transformed);

                     pthread_mutex_init(&g_mutex_sxfinfo, NULL);
                     g_layer_sxfinfo_map[layerName] = sxfInfoRecord;
                     pthread_mutex_destroy(&g_mutex_sxfinfo);
                 }
                 buildLayerInfo(rootLayer, layerName, sxfInfoRecord->getSheetReg(),
                                                      sxfInfoRecord->getMapReg(),
                                                      sxfInfoRecord->getEPSG());
              }
          }


      }while(0);
}


void WMSGetCapabilitiesOperation::buildLayerInfo(QDomElement &parentLayer,
                                                 const QByteArray& layerName,
                                                 LISTREGISTER* sheetReg,
                                                 MAPREGISTEREX* /*mapReg*/,
                                                 long int epsg)
{
    double bSW = sheetReg->BSouthWestCoordinate; ///< B ю-з
    double lSW = sheetReg->LSouthWestCoordinate; ///< L ю-з
    double bNW = sheetReg->BNorthWestCoordinate; ///< B с-з
    double lNW = sheetReg->LNorthWestCoordinate; ///< L с-з
    double bNE = sheetReg->BNorthEastCoordinate; ///< LongitudeB с-в
    double lNE = sheetReg->LNorthEastCoordinate; ///< L с-в
    double bSE = sheetReg->BSouthEastCoordinate; ///< B ю-в
    double lSE = sheetReg->LSouthEastCoordinate; ///< L ю-в

    double lW = fmin(lSW, lNW) * 180. / M_PI;
    double lE = fmax(lSE, lNE) * 180. / M_PI;
    double bN = fmax(bNW, bNE) * 180. / M_PI;
    double bS = fmin(bSW, bSE) * 180. / M_PI;

    double ySW = sheetReg->XSouthWest; ///< B ю-з
    double xSW = sheetReg->YSouthWest; ///< L ю-з
    double yNW = sheetReg->XNorthWest; ///< B с-з
    double xNW = sheetReg->YNorthWest; ///< L с-з
    double yNE = sheetReg->XNorthEast; ///< B с-в
    double xNE = sheetReg->YNorthEast; ///< L с-в
    double ySE = sheetReg->XSouthEast; ///< B ю-в
    double xSE = sheetReg->YSouthEast; ///< L ю-в

    double xW = fmin(xSW, xNW);
    double xE = fmax(xSE, xNE);
    double yN = fmax(yNW, yNE);
    double yS = fmin(ySW, ySE);

    size_t sheetNameLen = strlen(sheetReg->ListName) *2 + 1;
    char sheetName[sheetNameLen];
    convertToUtf8(sheetReg->ListName, sheetName,  sheetNameLen, 1);

        QDomElement layer;
        layer = doc->createElement("Layer");
        parentLayer.appendChild(layer);
        QDomText text;
        do {
            QDomElement element1;

            element1 = doc->createElement("Name");
            layer.appendChild(element1);
            text = doc->createTextNode(layerName);
            element1.appendChild(text);

            element1 = doc->createElement("Title");
            layer.appendChild(element1);
//            text = doc->createTextNode(sheetName);
//            element1.appendChild(text);

/*
            element1 = doc->createElement("Abstract");
            layer.appendChild(element1);
            text = doc->createTextNode(layerTitle);
            element1.appendChild(text);
*/
            element1 = doc->createElement("CRS");
            layer.appendChild(element1);

            QString epsgCode = QString("EPSG:%1").arg(epsg);
            text = doc->createTextNode(epsgCode);
            element1.appendChild(text);

            element1 = doc->createElement("EX_GeographicBoundingBox");
            layer.appendChild(element1);
            do {
                QDomElement element2;

                element2 = doc->createElement("westBoundLongitude");
                element1.appendChild(element2);
                text = doc->createTextNode(QString::number(lW));
                element2.appendChild(text);

                element2 = doc->createElement("eastBoundLongitude");
                element1.appendChild(element2);
                text = doc->createTextNode(QString::number(lE));
                element2.appendChild(text);

                element2 = doc->createElement("southBoundLatitude");
                element1.appendChild(element2);
                text = doc->createTextNode(QString::number(bS));
                element2.appendChild(text);

                element2 = doc->createElement("northBoundLatitude");
                element1.appendChild(element2);
                text = doc->createTextNode(QString::number(bN));
                element2.appendChild(text);
            }while(0);

            element1 = doc->createElement("BoundingBox");
            layer.appendChild(element1);
            element1.setAttribute("CRS", epsgCode);
            element1.setAttribute("minx", QString::number(xW));
            element1.setAttribute("miny", QString::number(yS));
            element1.setAttribute("maxx", QString::number(xE));
            element1.setAttribute("maxy", QString::number(yN));
/*
            element1.setAttribute("resx","0.01");
            element1.setAttribute("resy","0.01");
*/

/*
            element1 = doc->createElement("Dimension");
            layer.appendChild(element1);
*/
/*
            element1 = doc->createElement("Attribution");
            layer.appendChild(element1);
*/

/*
            element1 = doc->createElement("FeatureList");
            layer.appendChild(element1);
*/

/*
            element1 = doc->createElement("Style");
            layer.appendChild(element1);
*/

/*
            element1 = doc->createElement("Identifier");
            layer.appendChild(element1);
*/
/*
            element1 = doc->createElement("AuthorityURL");
            layer.appendChild(element1);
            do {
                QDomElement element2;
                element2 = doc->createElement("OnlineResource");
                element1.appendChild(element2);
            }while(0);
*/
        }while(0);

}

