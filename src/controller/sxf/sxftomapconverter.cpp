#include "sxftomapconverter.h"
#include "sxfutils.h"
#include <QFile>

//#include "gisapi.h"
#pragma GCC diagnostic ignored "-Wreorder"
#include "vecexapi.h"
#include "mapapi.h"
#pragma GCC diagnostic pop
#include "myexception.h"

void SxfToMapConverter::setCommonRscPath(QByteArray &rscDirPath){
    const char* rscDirPath_s = rscDirPath.constData();
    size_t rscDirPathLen = strlen(rscDirPath_s) * 2 + 1;
    char rscDirPath_c[rscDirPathLen];
    strcpy(rscDirPath_c, rscDirPath_s);

    mapSetCommonRscPath(rscDirPath_c);
}


HMAP SxfToMapConverter::dirToMap(QByteArray &dirPath, QByteArray &mapPath, bool transformed){
    if (!QFile::exists(dirPath)) {
        throw new MyException(qPrintable(QString("File %1 not found").arg(QString(dirPath))));
    }

    const char* dirPath_c = dirPath.constData();
    size_t dirPathLen = strlen(dirPath_c) * 2 + 1;
    char namedir[dirPathLen];
    strcpy(namedir, dirPath_c);

    const char* mapPath_c = mapPath.constData();
    size_t mapPathLen = strlen(mapPath_c) * 2 + 1;
    char namemap[mapPathLen];
    strcpy(namemap, mapPath_c);

//    if (!(LoadDirToMap(namedir,
//                       namemap, 0))){
//    throw new MyException(qPrintable(QString("Error in LoadDirToMap sxfPath=%1 mapPath=%2")
//                          .arg(QString(dirPath)).arg(QString(mapPath))));
//    }
    HMAP hmap = loadDir(namedir, namemap, transformed);
    if (!hmap){
    throw new MyException(qPrintable(QString("Error in LoadDirToMap sxfPath=%1 mapPath=%2")
                          .arg(QString(dirPath)).arg(QString(mapPath))));
    }
    return hmap;
}

HMAP SxfToMapConverter::sxfToMap(QByteArray &sxfPath, QByteArray &rscPath, QByteArray &mapPath, bool transformed){
        if (!QFile::exists(sxfPath)) {
            throw new MyException(qPrintable(QString("File %1 not found").arg(QString(sxfPath))));
        }
        if (!QFile::exists(rscPath)) {
            throw new MyException(qPrintable(QString("File %1 not found").arg(QString(rscPath))));
        }

        const char* sxfPath_c = sxfPath.constData();
        size_t sxfPathLen = strlen(sxfPath_c) + 1;
        char namesxf[sxfPathLen];
        strcpy(namesxf, sxfPath_c);

        const char* rscPath_c = rscPath.constData();
        size_t rscPathLen = strlen(rscPath_c) + 1;
        char namersc[rscPathLen];
        strcpy(namersc, rscPath_c);


        const char* mapPath_c = mapPath.constData();
        size_t mapPathLen = strlen(mapPath_c) + 1;
        char namemap[mapPathLen];
        strcpy(namemap, mapPath_c);

//        if (!(LoadSxfToMap(namesxf,
//                           namemap,
//                           namersc, 0))){
//            throw new MyException(qPrintable(QString("Error in LoadSxfToMap sxfPath=%1 rscPath=%2 mapPath=%3")
//                                  .arg(QString(sxfPath)).arg(QString(rscPath)).arg(QString(mapPath))));
//        }
        HMAP hmap = loadSxf(namesxf, namemap, namersc, transformed);
        if (!hmap){
            throw new MyException(qPrintable(QString("Error in LoadSxfToMap sxfPath=%1 rscPath=%2 mapPath=%3")
                                  .arg(QString(sxfPath)).arg(QString(rscPath)).arg(QString(mapPath))));
        }
        return hmap;
}

