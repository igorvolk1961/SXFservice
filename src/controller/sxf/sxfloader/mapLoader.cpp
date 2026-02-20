#include "mapLoader.h"
#include "SheetDescriptor.h"


void MapLoader::loadMap(const QString &mapFilePath){
    QFile f_map(mapFilePath);
#if QT_VERSION >= 0x040000
  if (!f_map.open(QIODevice::ReadOnly)){
#else
  if (!f_map.open(IO_ReadOnly)){
#endif
      throw QString("Cann't open file %1").arg(mapFilePath);
  }

    MapHead mapHead;
    try{
      readMapPassport(f_map, mapHead);
    } catch (QString message)  {
      f_map.close();
      throw message;
    }

    f_map.close();
}

void MapLoader::readMapPassport(QFile &f, MapHead &map){
#if QT_VERSION >= 0x040000
    QString mapFilePath = f.fileName();
#else
    QString mapFilePath = f.name();
#endif
    int   mapLabel;

#if QT_VERSION >= 0x040000
    qint64 pos = f.pos();
    f.read((char*) &mapLabel, 4);
    f.seek(pos);
#else
    QIODevice::Offset pos = f.at();
    f.readBlock((char*) &mapLabel, 4);
    f.at(pos);
#endif
    if (mapLabel != 0x00505350){
        QString message = QString("File %1 is not MAP\n Label is %2").arg(mapFilePath).arg(mapLabel);
        throw message;
    }
#if QT_VERSION >= 0x040000
    f.read((char*) &map, sizeof(MapHead));
    f.seek(pos + map.length);
#else
    f.readBlock((char*) &map, sizeof(MapHead));
    f.at(pos + map.length);
#endif

    int sheetDescriptorLength = sizeof(SheetDescriptor);

    for (unsigned int sheet = 0; sheet < map.sheetCount; ++sheet){
        SheetDescriptor sheetDescriptor;
#if QT_VERSION >= 0x040000
        f.read((char*)&sheetDescriptor, sheetDescriptorLength);
#else
        f.readBlock((char*)&sheetDescriptor, sheetDescriptorLength);
#endif
        if (sheetDescriptor.sheetLabel != 0x7F7F7F7F){
            QString message = QString("Wrong structure of file %1\n Label is %2 for sheet %3")
                              .arg(mapFilePath).arg(sheetDescriptor.sheetLabel).arg(sheet);
            throw message;
        }
    }
}

