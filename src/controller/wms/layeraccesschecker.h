#ifndef LAYERACCESSCHECHER_H
#define LAYERACCESSCHECHER_H

#include <QObject>
#include <QByteArray>
#include <QList>
#include <QJsonArray>

struct MemoryStruct {
  char *memory;
  size_t size;
};

struct LayerFilePathRecord{
    LayerFilePathRecord(QByteArray layerName, QByteArray filePath, QByteArray sourceFilePath){
        this->layerName = layerName;
        this->filePath = filePath;
        this->sourceFilePath = sourceFilePath;
    }
    QByteArray layerName;
    QByteArray filePath;
    QByteArray sourceFilePath;
};

class LayerAccessChecker:public QObject{
    Q_OBJECT
public:
    LayerAccessChecker();
    void checkLayerAccess(QByteArray &layers, QByteArray &jsessionId, QList<LayerFilePathRecord*> &layerFilePathList);
private:
    QByteArray postRequest(QJsonArray &layerArray, QByteArray &jsessionId);

    static size_t writeMemoryCallback(void *contents, size_t size, size_t nmemb, void *userp);
};


#endif // LAYERACCESSCHECHER_H
