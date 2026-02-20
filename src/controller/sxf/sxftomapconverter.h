#ifndef SXFTOMAPCONVERTER_H
#define SXFTOMAPCONVERTER_H

#include <QByteArray>
#include "maptype.h"

class SxfToMapConverter{
 public :
    static HMAP dirToMap(QByteArray &dirPath, QByteArray &mapPath, bool transformed);
    static HMAP sxfToMap(QByteArray &sxfPath, QByteArray &rscPath, QByteArray &mapPath, bool transformed);
    static void setCommonRscPath(QByteArray &rscDirPath);
};

#endif // SXFTOMAPCONVERTER_H
