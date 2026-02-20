#ifndef MAPLOADER_H
#define MAPLOADER_H

#include "qfile.h"
#include "qstring.h"

#include "MapHead.h"

class MapLoader{
public:
    void readMapPassport(QFile &f, MapHead &map);
    void loadMap(const QString &mapFilePath);
};

#endif // MAPLOADER_H
