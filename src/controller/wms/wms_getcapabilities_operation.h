#ifndef WMSGETCAPABILITIESOPERATION_H
#define WMSGETCAPABILITIESOPERATION_H

#include <QString>
#include <QMap>
#include <QtXml>
#include <QJsonArray>
#include "mapimpl.h"
#include "layeraccesschecker.h"

class QDomDocument;
class QDomElement;
class QStringList;
class QMutex;

class WMSGetCapabilitiesOperation
{
public:
    WMSGetCapabilitiesOperation(QDomDocument* doc);
    WMSGetCapabilitiesOperation(QDomDocument* doc, QList<LayerFilePathRecord*> &layerList);
    ~WMSGetCapabilitiesOperation();
public:
    void process(QByteArray host, bool full);
private:
    void buildServiceInfo(QDomElement &root);
    void buildCapabilityInfo(QDomElement &root, QByteArray host);
    void buildLayerInfo(QDomElement &rootLayer, const QByteArray& layerName,
                        LISTREGISTER* sheetReg, MAPREGISTEREX* mapReg, long int epsg);
private:
    QDomDocument* doc;
    QList<LayerFilePathRecord*> layerList;
};

#endif // WMSGETCAPABILITIESOPERATION_H
