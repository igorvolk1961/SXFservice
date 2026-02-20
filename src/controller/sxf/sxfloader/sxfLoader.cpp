#include "qfileinfo.h"
#include "qdir.h"
#if QT_VERSION >= 0x040000
#include "qdebug.h"
#include "qbytearray.h"
#endif

#include <math.h>

#include "sxfLoader.h"
#include "sxf4.h"
#include "sxf3.h"
#include "sxfutils.h"
#include "gauss_kruger.h"
#include "transform_crs.h"
#include "meteosymbols.h"

#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wreorder"
#include  "vecexapi.h"
#include  "mapdef.h"
#pragma GCC diagnostic pop
#pragma GCC diagnostic pop

#include  "global.h"

//#include  "maplist.h"
//#include  "veclist.h"
//#include  "seeklist.h"
//#include  "rsclist.h"
//#include  "loglist.h"

//extern MAPAPILIST ApiList;
//extern VECAPILIST VecApiList;
//extern SEEKAPILIST SeekApiList;
//extern RSCAPILIST RscApiList;
//extern LOGAPILIST LogApiList;

int DEBUG = 1; // 1 - file param; 2 - object param; 3 - object details; 4 - xy
int LIST_COUNT_LIMIT = 33;
int MAX_POINT_COUNT_PER_COMMIT = 760;

const char* pszEncoding_WIN1251 = "CP1251";
const char* pszEncoding_KOI8R = "KOI8-R";
const char* pszEncoding_UTF8 = "UTF-8";
const char* pszEncoding_CP866 = "CP866";


#if QT_VERSION >= 0x040000
#else
#define qAbs QABS
#endif

#define SXF_PASSPORT(x) (version==3)?sxfPasp3->x:sxfPasp4->x
#define SXF_DESCRIPTOR(x) (version==3)?descriptor3->x:descriptor4->x
#define SXF_RECORD(x) (version==3)?((SXFHEAD3*)(record))->x:((SXFHEAD4*)(record))->x

#define IDDIR        0x0D524944         // DIR
#define IDRSC        0x00435352         // RSC
#define IDSXF        0x00465853         // SXF
#define EDITION_2_31 0x0231             // 2.31
#define EDITION_3_00 0x0300             // 3.00
#define IDSXFDATA    0x00544144         // DAT
#define IDSXFRECORD  0x7FFF7FFF
#define IDSXFDRAW    0x7FFF7FFE

void SXFPassport::recalcCoordinates(double &x, double &y) {
    if (coordinateFlag == 0) {
        double dx = x - frame_sw_x;
        double dy = y - frame_sw_y;
        x = sw_x + dx * scale / deviceCapability;
        y = sw_y + dy * scale / deviceCapability;
    }
}

bool SxfLoader::readSxfPassport(QFile &f, MAPREGISTEREX* map,  LISTREGISTER* sheet, SXFPassport* sxfPassport){
#if QT_VERSION >= 0x040000
    QString sxfFilePath = f.fileName();
    QByteArray ba = sxfFilePath.toLatin1();
    char* c_sxfFilePath = ba.data();
#else
    QString sxfFilePath = f.name();
    const char* c_sxfFilePath = sxfFilePath.ascii();
#endif
    int   SxfLabel;
    int   passportLength = 0;
    int   descriptorLength = 0;
    short Edition;
    short Edition2;
    memset(map, 0, sizeof(MAPREGISTEREX));
    memset(sheet, 0, sizeof(LISTREGISTER));

#if QT_VERSION >= 0x040000
    qint64 pos = f.pos();
    f.read((char*) &SxfLabel, 4);
#else
    QIODevice::Offset pos = f.at();
    f.readBlock((char*) &SxfLabel, 4);
#endif
    if (SxfLabel != 0x00465853) {
        QString message = QString("File %1 is not SXF\n Label is %2").arg(sxfFilePath).arg(SxfLabel);
        throw message;
    }
#if QT_VERSION >= 0x040000
    f.read((char*) &passportLength, 4);
    f.read((char*) &Edition, 2);
    f.read((char*) &Edition2, 2);
#else
    f.readBlock((char*) &passportLength, 4);
    f.readBlock((char*) &Edition, 2);
    f.readBlock((char*) &Edition2, 2);
#endif

/*
    if (Edition == 0x0210){
      descriptorLength = sizeof (DESCRIPTOR3);
      version = 3;
      min_version = 210;
    } else
    if (Edition == 0x0220){
      descriptorLength = sizeof (DESCRIPTOR3);
      version = 3;
      min_version = 220;
    } else
    if (Edition == 0x0230){
      descriptorLength = sizeof (DESCRIPTOR3);
      version = 3;
      min_version = 230;
    } else
    if (Edition == 0x0231){
      descriptorLength = sizeof (DESCRIPTOR3);
      version = 3;
      min_version = 231;
    } else
    if (Edition == 0x0300){
     descriptorLength = sizeof (DESCRIPTOR3);
     version = 3;
     min_version = 300;
    } else
*/
    if ((Edition == 0)&& (Edition2 == 4)){
      descriptorLength = sizeof (DESCRIPTOR4);
      version = 4;
    } else {
      QString message = QString("Unsupported version of SXF in %1").arg(sxfFilePath);
      return false;
    }

    char* buff_p = new char[passportLength];
    char* buff_d = new char[descriptorLength];

#if QT_VERSION >= 0x040000
    f.seek(pos);
    /*int res = */ f.read(buff_p, passportLength);
    /*res = */ f.read(buff_d, descriptorLength);
#else
    f.at(pos);
    /*int res = */ f.readBlock(buff_p, passportLength);
    /*res =*/ f.readBlock(buff_d, descriptorLength);
#endif

    SXFPASP3* sxfPasp3 = 0;
    SXFPASP4* sxfPasp4 = 0;
    DESCRIPTOR3* descriptor3 = 0;
    DESCRIPTOR4* descriptor4 = 0;

    if (version == 3){
        sxfPasp3 = (SXFPASP3*)buff_p;
        descriptor3 = (DESCRIPTOR3*)buff_d;

        sheet->XSouthWest = sxfPasp3->XSouthWestCoordinate * 0.1;
        sheet->YSouthWest = sxfPasp3->YSouthWestCoordinate * 0.1;
        sheet->XNorthWest = sxfPasp3->XNorthWestCoordinate * 0.1;
        sheet->YNorthWest = sxfPasp3->YNorthWestCoordinate * 0.1;
        sheet->XNorthEast = sxfPasp3->XNorthEastCoordinate * 0.1;
        sheet->YNorthEast = sxfPasp3->YNorthEastCoordinate * 0.1;
        sheet->XSouthEast = sxfPasp3->XSouthEastCoordinate * 0.1;
        sheet->YSouthEast = sxfPasp3->YSouthEastCoordinate * 0.1;

        sheet->BSouthWestCoordinate = sxfPasp3->BSouthWestCoordinate / 100000000;
        sheet->LSouthWestCoordinate = sxfPasp3->LSouthWestCoordinate / 100000000;
        sheet->BNorthWestCoordinate = sxfPasp3->BNorthWestCoordinate / 100000000;
        sheet->LNorthWestCoordinate = sxfPasp3->LNorthWestCoordinate / 100000000;
        sheet->BNorthEastCoordinate = sxfPasp3->BNorthEastCoordinate / 100000000;
        sheet->LNorthEastCoordinate = sxfPasp3->LNorthEastCoordinate / 100000000;
        sheet->BSouthEastCoordinate = sxfPasp3->BSouthEastCoordinate / 100000000;
        sheet->LSouthEastCoordinate = sxfPasp3->LSouthEastCoordinate / 100000000;

        sheet->MeridianAngle = sxfPasp3->MeridianAngle / 100000000;

        map->DataProjection = sxfPasp3->ProjectionFlag;

        map->FirstMainParallel = sxfPasp3->FirstMainParallel / 100000000;
        map->SecondMainParallel = sxfPasp3->SecondMainParallel / 100000000;
        map->AxisMeridian = sxfPasp3->AxisMeridian / 100000000;
        map->MainPointParallel = sxfPasp3->MainPointParallel / 100000000; //

    } else {
        sxfPasp4 = (SXFPASP4*)buff_p;
        descriptor4 = (DESCRIPTOR4*)buff_d;

        sheet->XSouthWest = sxfPasp4->XSouthWestCoordinate;
        sheet->YSouthWest = sxfPasp4->YSouthWestCoordinate;
        sheet->XNorthWest = sxfPasp4->XNorthWestCoordinate;
        sheet->YNorthWest = sxfPasp4->YNorthWestCoordinate;
        sheet->XNorthEast = sxfPasp4->XNorthEastCoordinate;
        sheet->YNorthEast = sxfPasp4->YNorthEastCoordinate;
        sheet->XSouthEast = sxfPasp4->XSouthEastCoordinate;
        sheet->YSouthEast = sxfPasp4->YSouthEastCoordinate;

        sheet->BSouthWestCoordinate = sxfPasp4->BSouthWestCoordinate;
        sheet->LSouthWestCoordinate = sxfPasp4->LSouthWestCoordinate;
        sheet->BNorthWestCoordinate = sxfPasp4->BNorthWestCoordinate;
        sheet->LNorthWestCoordinate = sxfPasp4->LNorthWestCoordinate;
        sheet->BNorthEastCoordinate = sxfPasp4->BNorthEastCoordinate;
        sheet->LNorthEastCoordinate = sxfPasp4->LNorthEastCoordinate;
        sheet->BSouthEastCoordinate = sxfPasp4->BSouthEastCoordinate;
        sheet->LSouthEastCoordinate = sxfPasp4->LSouthEastCoordinate;

        sheet->YearMagneticAngle = sxfPasp4->MagneticAngleChange;

        sheet->MeridianAngle = sxfPasp4->MeridianAngle;

        strcpy(sheet->DateAngle, sxfPasp4->MagneticMeasureDate);

        map->DataProjection = 1;

        map->FirstMainParallel = sxfPasp4->FirstMainParallel;
        map->SecondMainParallel = sxfPasp4->SecondMainParallel;
        map->AxisMeridian = sxfPasp4->AxisMeridian;
        map->MainPointParallel = sxfPasp4->MainPointParallel;
    }

    strcpy(sheet->Nomenclature, SXF_PASSPORT(Nomenclature));
    strcpy(sheet->ListName, SXF_PASSPORT(SheetName));
    strcpy(sheet->FileName, c_sxfFilePath);

    sheet->Length = sizeof(LISTREGISTER);
    sheet->MaterialKind = SXF_PASSPORT(MaterialKind);
    sheet->MaterialType = SXF_PASSPORT(MapType);
    sheet->ReliefHeight = SXF_PASSPORT(ReliefHeight);
    strcpy(sheet->Date, SXF_PASSPORT(Date));

    sheet->MagneticAngle = SXF_PASSPORT(MagneticAngle);

    strcpy(map->Name, sheet->ListName);

    map->Length = sizeof(MAPREGISTEREX);
    map->Scale = SXF_PASSPORT(Scale);
    map->ProjectionFlag = SXF_PASSPORT(ProjectionFlag);
    map->EllipsoideKind = SXF_PASSPORT(EllipsoideKind);
    map->HeightSystem = SXF_PASSPORT(HeightSystem);
    map->MaterialProjection = SXF_PASSPORT(MaterialProjection);
    map->CoordinateSystem = SXF_PASSPORT(CoordinateSystem);
    map->PlaneUnit = SXF_PASSPORT(PlaneUnit);
    map->HeightUnit = SXF_PASSPORT(HeightUnit);
    map->FrameKind = SXF_PASSPORT(FrameKind);
    map->MapType = SXF_PASSPORT(MapType);
    map->DeviceCapability = SXF_PASSPORT(DeviceCapability);

    map->FlagRealPlace = SXF_PASSPORT(CoordinateFlag);

    long int dataLabel = SXF_DESCRIPTOR(DataLabel);
    if (dataLabel != IDSXFDATA) {
        QString message =QString("Wrong SXF structure in file %1").arg(sxfFilePath);
        throw message;
    }

    sxfPassport->coordinateFlag = SXF_PASSPORT(CoordinateFlag);
    if (version == 3) {
        sxfPassport->encodingFlag = 0;
    } else {
        sxfPassport->encodingFlag = sxfPasp4->EncodingFlag;
    }
    sxfPassport->planeUnit = SXF_PASSPORT(PlaneUnit);
    sxfPassport->frame_sw_x = SXF_PASSPORT(XSouthWestLocation);
    sxfPassport->frame_sw_y = SXF_PASSPORT(YSouthWestLocation);
    sxfPassport->scale = SXF_PASSPORT(Scale);
    sxfPassport->deviceCapability = SXF_PASSPORT(DeviceCapability);

    sxfPassport->sw_x = SXF_PASSPORT(XSouthWestCoordinate);
    sxfPassport->sw_y = SXF_PASSPORT(YSouthWestCoordinate);

//    strcpy(sxfPassport->filePath, c_sxfFilePath);
//    strcpy(sxfPassport->sheetName, SXF_PASSPORT(SheetName));
    sxfPassport->recordCount = SXF_DESCRIPTOR(DataRecordAmount);

    delete  sxfPasp3;
    delete  sxfPasp4;
    delete  descriptor3;
    delete  descriptor4;

    return true;
}

HMAP SxfLoader::loadSxfs(const QStringList &sxfFilePaths, const QString &mapFilePath,
                         const QString &rscFilePath, const QString &mapTitle,
                         MAPREGISTEREX* dest_map, bool transformToPseudoMercator){

//    transformToPseudoMercator = false;


        ConverterHandler converterHandler;

        QFileInfo fi(mapFilePath);
    #if QT_VERSION >= 0x040000
        QDir newMapDir = fi.absoluteDir();
        QString dirPath = newMapDir.absolutePath();
        if (!newMapDir.exists()){
          bool res = newMapDir.mkpath(dirPath);
          if (!res){
              qDebug()<<"Cann't create dir "<<newMapDir.absolutePath();
              return 0;
          }
        }
        if (DEBUG > 0) qDebug()<<"mapFilePath = "<< mapFilePath;
        if (DEBUG > 0) qDebug()<<"rscFilePath = "<< rscFilePath;
    #else
        QDir newMapDir(fi.dirPath(true));
        QString dirPath = newMapDir.absPath();
        if (!newMapDir.exists()){
          bool res = newMapDir.mkdir(dirPath, true);
          if (!res){
              qDebug("Cann't create dir %s", newMapDir.absPath().ascii());
              return 0;
          }
        }
        if (DEBUG > 0) qDebug("mapFilePath = %s", mapFilePath.ascii());
        if (DEBUG > 0) qDebug("rscFilePath = %s", rscFilePath.ascii());
    #endif

      HMAP hmap = 0;
      HMAP hmap_tmp = 0;
      QString mapFilePath_tmp = dirPath + "_tmp/tmp.map";

      try {
        int sxfFilePathCount = sxfFilePaths.count();
        if (DEBUG > 0) qDebug("sxfFilePathCount=%d", sxfFilePathCount);
        int maxListCount = 1;
        while ((sxfFilePathCount / maxListCount) > LIST_COUNT_LIMIT){
            maxListCount *= 2;
        }

        //        maxListCount = 64;

        int list = 0;
        int listCount = 1;
        int j0 = 0;
        bool createNewList = true;
        int recordNum = 0;
        double minY = +1.e10;
        double maxY = -1.e10;

        HRSC hrsc = 0;
        LISTREGISTER dest_sheet;
        for (int j = 0; j < sxfFilePathCount; ++j){
          int list_src = j + 1;

#if QT_VERSION >= 0x040000
          QString sxfFilePath = sxfFilePaths.at(j);
#else
          QString sxfFilePath = *(sxfFilePaths.at(j));
#endif
          if (DEBUG > 0) qDebug("list_src=%d", list_src);
#if QT_VERSION >= 0x040000
          if (DEBUG > 0) qDebug()<<"sxfFilePath = "<< sxfFilePath;
#else
          if (DEBUG > 0) qDebug("sxfFilePath = %s", sxfFilePath.ascii());
#endif
          if (j == 0){
            list = 1;
            hmap = createMap(sxfFilePaths,
                             sxfFilePath, mapFilePath, mapFilePath_tmp,
                             rscFilePath, mapTitle, dest_map, &dest_sheet,
                             transformToPseudoMercator, hmap_tmp, converterHandler,
                             recordNum, maxListCount, listCount, minY, maxY, hrsc);

          } else {
            hmap = appendToMap(createNewList,
                             sxfFilePath, mapFilePath_tmp, rscFilePath,
                             hmap, list, list_src, dest_map, &dest_sheet,
                             transformToPseudoMercator, hmap_tmp, converterHandler,
                             recordNum, maxListCount, listCount, minY, maxY, false, hrsc);
          }
          if (listCount > maxListCount){
            createNewList = true;
            listCount = 1;
            j0 = j0 + maxListCount;
            recordNum = 0;
        } else {
            createNewList = false;
        }
       if (hmap == 0) break;
      }
      if (sxfFilePathCount > 1)  {
          double b1 = -M_PI /180 * 85;
          double l1 = -M_PI;
          double x1, y1;
          if (transformToPseudoMercator) {
            bl2PseudoMercator(b1, l1, &x1, &y1);
          }
          double b2 = +M_PI /180 * 85;
          double l2 = +M_PI;
          double x2, y2;
          if (transformToPseudoMercator) {
            bl2PseudoMercator(b2, l2, &x2, &y2);
          }
          double earthSize = y2 - y1;
          double mapSize = maxY - minY;
          double r = qAbs(mapSize - earthSize)/earthSize;
          if (r < 0.2) {
              appendEarthExtension(createNewList, sxfFilePaths, mapFilePath_tmp, rscFilePath,
                                   hmap, list, dest_map, transformToPseudoMercator, hmap_tmp, converterHandler,
                                   recordNum, maxListCount, listCount, minY, maxY, hrsc);
          }
      }

      if (hmap_tmp != 0){
        deleteTmpMap(hmap_tmp, mapFilePath_tmp);
      }

      converterHandler.closeAll();

    } catch(QString message){
  #if QT_VERSION >= 0x040000
            qDebug()<<message;
  #else
            qDebug("%s", message.ascii());
  #endif
            throw message;
    }
    return hmap;
}

void SxfLoader::calcBorder(QFile &f_sxf, HMAP hmap_src, int list_src, LISTREGISTER* sheetReg, SXFPassport* sxfPassport){
#if QT_VERSION >= 0x040000
    qint64 pos_0 = f_sxf.pos();
#else
    QIODevice::Offset pos_0 = f_sxf.at();
#endif

    sheetReg->XNorthEast = -1.e12; // xmax
    sheetReg->YNorthEast = -1.e12; // ymax
    sheetReg->XNorthWest = -1.e12; // xmax
    sheetReg->YNorthWest = +1.e12; // ymin
    sheetReg->XSouthEast = +1.e12; // xmin
    sheetReg->YSouthEast = -1.e12; // ymax
    sheetReg->XSouthWest = +1.e12; // xmin
    sheetReg->YSouthWest = +1.e12; // ymin

    try {
        ConverterHandler converterHandler;
        int recordNum = 0;
        readSxfData(0, 0, list_src, f_sxf, NULL, sheetReg, sxfPassport, NULL, true, 0, hmap_src, converterHandler,
                    recordNum, 0., 0, false);
    } catch (QString message)  {
        throw message;
    }


#if QT_VERSION >= 0x040000
    f_sxf.seek(pos_0);
#else
    f_sxf.at(pos_0);
#endif
}


void SxfLoader::deleteTmpMap(HMAP hmap_tmp, const QString &mapFilePath_tmp){
    map->DeleteMap(hmap_tmp);
    QFileInfo fi(mapFilePath_tmp);
#if QT_VERSION >= 0x040000
    QString dirPath = fi.absolutePath();
#else
    QString dirPath = fi.dirPath(true);
#endif
    clearDir(dirPath);

    QFileInfo dir_fi(dirPath);
#if QT_VERSION >= 0x040000
    QString parentDirPath = dir_fi.absolutePath();
#else
    QString parentDirPath = dir_fi.dirPath();
#endif
    QString dirName = dir_fi.fileName();
    QDir parentDir(parentDirPath);
    parentDir.remove(dirName);
}

HMAP SxfLoader::openTmpMap(const char* cc_sxfFilePath, const char* cc_mapFilePath_tmp, const char* cc_rscFilePath){
    char* c_sxfFilePath = new char[strlen(cc_sxfFilePath) + 1];
    strcpy(c_sxfFilePath, cc_sxfFilePath);
    char* c_mapFilePath_tmp = new char[strlen(cc_mapFilePath_tmp) + 1];
    strcpy(c_mapFilePath_tmp, cc_mapFilePath_tmp);
    char* c_rscFilePath = new char[strlen(cc_rscFilePath) + 1];
    strcpy(c_rscFilePath, cc_rscFilePath);

    QFileInfo fi(c_mapFilePath_tmp);
#if QT_VERSION >= 0x040000
    QDir newMapDir = fi.absoluteDir();
    QString dirPath = newMapDir.absolutePath();
    if (!newMapDir.exists()){
      bool res = newMapDir.mkpath(dirPath);
#else
    QDir newMapDir(fi.dirPath(true));
    QString dirPath = newMapDir.absPath();
    if (!newMapDir.exists()){
      bool res = newMapDir.mkdir(dirPath, true);
#endif
      if (!res){
          throw QString("Cann't create dir %1").arg(dirPath);
      }
    }

    int result = map->vecLoadSxfToMap(c_sxfFilePath, c_mapFilePath_tmp, c_rscFilePath, 0);
    if (result == 0) {
        throw QString("Cann't create map %1 from %2 and %3").arg(c_mapFilePath_tmp).arg(c_sxfFilePath).arg(c_rscFilePath);
    }
    HMAP hmap_tmp = map->OpenData(cc_mapFilePath_tmp, GENERIC_READ);
//    Logmap->LogAccess(hmap_tmp, hmap_tmp, 0);
    delete c_sxfFilePath;
    delete c_mapFilePath_tmp;
    delete c_rscFilePath;
    if (hmap_tmp == 0){
        throw QString("Cann't open map %1").arg(cc_mapFilePath_tmp);
    }
    return hmap_tmp;
}

void SxfLoader::shiftBorders(LISTREGISTER * src_sheet, double shiftL,
    HMAP hmap_tmp, MAPREGISTEREX* src_map,  MAPREGISTEREX* dest_map,  bool transformToPseudoMercator){
    src_sheet->LNorthEastCoordinate += shiftL;
    src_sheet->LNorthWestCoordinate += shiftL;
    src_sheet->LSouthEastCoordinate += shiftL;
    src_sheet->LSouthWestCoordinate += shiftL;
    transformFromGeo(src_sheet->BNorthEastCoordinate, src_sheet->LNorthEastCoordinate, // hmap_tmp используется, если мы сохраняем исходную проекцию
                 src_sheet->XNorthEast, src_sheet->YNorthEast, hmap_tmp, src_map, dest_map, transformToPseudoMercator);  //например, при сшивке листов для пользователя
    transformFromGeo(src_sheet->BNorthWestCoordinate, src_sheet->LNorthWestCoordinate,
                 src_sheet->XNorthWest, src_sheet->YNorthWest, hmap_tmp, src_map, dest_map, transformToPseudoMercator); // src_map используется для получения
    transformFromGeo(src_sheet->BSouthEastCoordinate, src_sheet->LSouthEastCoordinate,                                           // исходного эллипсоида при преобразованиии
                 src_sheet->XSouthEast, src_sheet->YSouthEast, hmap_tmp, src_map, dest_map, transformToPseudoMercator); // системы координат
    transformFromGeo(src_sheet->BSouthWestCoordinate, src_sheet->LSouthWestCoordinate,
                 src_sheet->XSouthWest, src_sheet->YSouthWest, hmap_tmp, src_map, dest_map, transformToPseudoMercator);
}

void SxfLoader::copyBorders(LISTREGISTER * dest_sheet, LISTREGISTER * src_sheet){
        dest_sheet->XNorthEast = src_sheet->XNorthEast; // xmax
        dest_sheet->BNorthEastCoordinate = src_sheet->BNorthEastCoordinate;
        dest_sheet->YNorthEast = src_sheet->YNorthEast; // ymax
        dest_sheet->LNorthEastCoordinate = src_sheet->LNorthEastCoordinate;
        dest_sheet->XNorthWest = src_sheet->XNorthWest; // xmax
        dest_sheet->BNorthWestCoordinate = src_sheet->BNorthWestCoordinate;
        dest_sheet->YNorthWest = src_sheet->YNorthWest; // ymin
        dest_sheet->LNorthWestCoordinate = src_sheet->LNorthWestCoordinate;
        dest_sheet->XSouthEast = src_sheet->XSouthEast; // xmin
        dest_sheet->BSouthEastCoordinate = src_sheet->BSouthEastCoordinate;
        dest_sheet->YSouthEast = src_sheet->YSouthEast; // ymax
        dest_sheet->LSouthEastCoordinate = src_sheet->LSouthEastCoordinate;
        dest_sheet->XSouthWest = src_sheet->XSouthWest; // xmin
        dest_sheet->BSouthWestCoordinate = src_sheet->BSouthWestCoordinate;
        dest_sheet->YSouthWest = src_sheet->YSouthWest; // ymin
        dest_sheet->LSouthWestCoordinate = src_sheet->LSouthWestCoordinate;
}


void SxfLoader::calcBorders(int j0, const QStringList &sxfFilePaths,
                            HMAP hmap_tmp, MAPREGISTEREX* dest_map, LISTREGISTER * dest_sheet,
                            bool transformToPseudoMercator, int maxListCount, double &minY, double &maxY){
    dest_sheet->XNorthEast = -1.e12; // xmax
    dest_sheet->YNorthEast = -1.e12; // ymax
    dest_sheet->XNorthWest = -1.e12; // xmax
    dest_sheet->YNorthWest = +1.e12; // ymin
    dest_sheet->XSouthEast = +1.e12; // xmin
    dest_sheet->YSouthEast = -1.e12; // ymax
    dest_sheet->XSouthWest = +1.e12; // xmin
    dest_sheet->YSouthWest = +1.e12; // ymin
    int j_end = j0 + maxListCount;
    if (j_end > sxfFilePaths.count()){
        j_end = sxfFilePaths.count();
    }
    for (int j=j0; j<j_end; ++j){
#if QT_VERSION >= 0x040000
        QString sxfFilePath = sxfFilePaths.at(j);
        QFile f_sxf(sxfFilePath);
        if (!f_sxf.open(QIODevice::ReadOnly)){
#else
         QString sxfFilePath = *(sxfFilePaths.at(j));
         QFile f_sxf(sxfFilePath);
        if (!f_sxf.open(IO_ReadOnly)){
#endif
          throw QString("Cann't open file %1").arg(sxfFilePath);
        }
        MAPREGISTEREX src_map;
        LISTREGISTER src_sheet;
        SXFPassport sxfPassport;
        readSxfPassport(f_sxf, &src_map, &src_sheet, &sxfPassport);

        if(minY > src_sheet.YNorthWest) {
           minY = src_sheet.YNorthWest;
        }
        if(maxY < src_sheet.YNorthEast) {
           maxY = src_sheet.YNorthEast;
        }

        if (!equalMaps(&src_map, dest_map)){
          transformFromGeo(src_sheet.BNorthEastCoordinate, src_sheet.LNorthEastCoordinate, // hmap_tmp используется, если мы сохраняем исходную проекцию
                       src_sheet.XNorthEast, src_sheet.YNorthEast, hmap_tmp, &src_map, dest_map, transformToPseudoMercator);  //например, при сшивке листов для пользователя
          transformFromGeo(src_sheet.BNorthWestCoordinate, src_sheet.LNorthWestCoordinate,
                       src_sheet.XNorthWest, src_sheet.YNorthWest, hmap_tmp, &src_map, dest_map, transformToPseudoMercator); // src_map используется для получения
          transformFromGeo(src_sheet.BSouthEastCoordinate, src_sheet.LSouthEastCoordinate,                                           // исходного эллипсоида при преобразованиии
                       src_sheet.XSouthEast, src_sheet.YSouthEast, hmap_tmp, &src_map, dest_map, transformToPseudoMercator); // системы координат
          transformFromGeo(src_sheet.BSouthWestCoordinate, src_sheet.LSouthWestCoordinate,
                       src_sheet.XSouthWest, src_sheet.YSouthWest, hmap_tmp, &src_map, dest_map, transformToPseudoMercator);
      }

//        qDebug("list=%d after", j + 1);
//        qDebug("src_sheet.XNorthEast=%0.0f, src_sheet.YNorthEast=%0.0f", src_sheet.XNorthEast, src_sheet.YNorthEast);
//        qDebug("src_sheet.BNorthEastCoordinate=%0.6f, src_sheet.LNorthEastCoordinate=%0.6f", src_sheet.BNorthEastCoordinate/M_PI*180., src_sheet.LNorthEastCoordinate/M_PI*180.);
//        qDebug("src_sheet.XNorthWest=%0.0f, src_sheet.YNorthWest=%0.0f", src_sheet.XNorthWest, src_sheet.YNorthWest);
//        qDebug("src_sheet.BNorthWestCoordinate=%0.6f, src_sheet.LNorthWestCoordinate=%0.6f", src_sheet.BNorthWestCoordinate/M_PI*180., src_sheet.LNorthWestCoordinate/M_PI*180.);
//        qDebug("src_sheet.XSouthEast=%0.0f, src_sheet.YSouthEast=%0.0f", src_sheet.XSouthEast, src_sheet.YSouthEast);
//        qDebug("src_sheet.BSouthEastCoordinate=%0.6f, src_sheet.LSouthEastCoordinate=%0.6f", src_sheet.BSouthEastCoordinate/M_PI*180., src_sheet.LSouthEastCoordinate/M_PI*180.);
//        qDebug("src_sheet.XSouthWest=%0.0f, src_sheet.YSouthWest=%0.0f", src_sheet.XSouthWest, src_sheet.YSouthWest);
//        qDebug("src_sheet.BSouthWestCoordinate=%0.6f, src_sheet.LSouthWestCoordinate=%0.6f", src_sheet.BSouthWestCoordinate/M_PI*180., src_sheet.LSouthWestCoordinate/M_PI*180.);

        if (dest_sheet->XNorthEast < src_sheet.XNorthEast) {
            dest_sheet->XNorthEast = src_sheet.XNorthEast; // xmax
            dest_sheet->BNorthEastCoordinate = src_sheet.BNorthEastCoordinate;
        }
        if (dest_sheet->YNorthEast < src_sheet.YNorthEast) {
            dest_sheet->YNorthEast = src_sheet.YNorthEast; // ymax
            dest_sheet->LNorthEastCoordinate = src_sheet.LNorthEastCoordinate;
        }
        if (dest_sheet->XNorthWest < src_sheet.XNorthWest) {
            dest_sheet->XNorthWest = src_sheet.XNorthWest; // xmax
            dest_sheet->BNorthWestCoordinate = src_sheet.BNorthWestCoordinate;
        }
        if (dest_sheet->YNorthWest > src_sheet.YNorthWest) {
            dest_sheet->YNorthWest = src_sheet.YNorthWest; // ymin
            dest_sheet->LNorthWestCoordinate = src_sheet.LNorthWestCoordinate;
        }
        if (dest_sheet->XSouthEast > src_sheet.XSouthEast) {
            dest_sheet->XSouthEast = src_sheet.XSouthEast; // xmin
            dest_sheet->BSouthEastCoordinate = src_sheet.BSouthEastCoordinate;
        }
        if (dest_sheet->YSouthEast < src_sheet.YSouthEast) {
            dest_sheet->YSouthEast = src_sheet.YSouthEast; // ymax
            dest_sheet->LSouthEastCoordinate = src_sheet.LSouthEastCoordinate;
        }
        if (dest_sheet->XSouthWest > src_sheet.XSouthWest){
            dest_sheet->XSouthWest = src_sheet.XSouthWest; // xmin
            dest_sheet->BSouthWestCoordinate = src_sheet.BSouthWestCoordinate;
        }
        if (dest_sheet->YSouthWest > src_sheet.YSouthWest) {
            dest_sheet->YSouthWest = src_sheet.YSouthWest; // ymin
            dest_sheet->LSouthWestCoordinate = src_sheet.LSouthWestCoordinate;
        }
    }
}

void SxfLoader::correctSheet(QFile &f, MAPREGISTEREX* map, LISTREGISTER* sheet, SXFPassport* sxfPassport,
                             HMAP hmap_tmp, HMAP hmap_src, int list_src){
    bool cylindical = (map->MaterialProjection == GAUSSCONFORMAL)||
                      (map->MaterialProjection == MERCATORMAP)||
                      (map->MaterialProjection == WEBMERCATOR)||
                      (map->MaterialProjection == MERCATOR_2SP);
                      (map->MaterialProjection == LATITUDELONGITUDE);

    if ((sheet->LNorthEastCoordinate == sheet->LNorthWestCoordinate)&&
        (sheet->LSouthEastCoordinate == sheet->LSouthWestCoordinate)&&
        (sheet->BNorthEastCoordinate == sheet->BSouthEastCoordinate)&&
        (sheet->BNorthWestCoordinate == sheet->BSouthWestCoordinate)){

        qDebug("Frame is empty");
        if ((sheet->YNorthEast == sheet->YNorthWest)&&
            (sheet->YSouthEast == sheet->YSouthWest)&&
            (sheet->XNorthEast == sheet->XSouthEast)&&
            (sheet->XNorthWest == sheet->XSouthWest)){
            qDebug("GeoFrame is empty");
            calcBorder(f, hmap_src, list_src, sheet, sxfPassport);
        }

        if (map->MaterialProjection == GAUSSCONFORMAL){
            map->ZoneNumber = getZone(sheet, map->Scale);
        }

        transformToGeo(sheet->XNorthEast, sheet->YNorthEast,
                       sheet->BNorthEastCoordinate, sheet->LNorthEastCoordinate, hmap_tmp, map);  // hmap_tmp используется
        transformToGeo(sheet->XNorthWest, sheet->YNorthWest,                                                 // если исходная проекция
                       sheet->BNorthWestCoordinate, sheet->LNorthWestCoordinate, hmap_tmp, map);  // не Гаусс-Крюгер
        transformToGeo(sheet->XSouthEast, sheet->YSouthEast,
                       sheet->BSouthEastCoordinate, sheet->LSouthEastCoordinate, hmap_tmp, map);
        transformToGeo(sheet->XSouthWest, sheet->YSouthWest,
                       sheet->BSouthWestCoordinate, sheet->LSouthWestCoordinate, hmap_tmp, map);
    }
    if (map->MaterialProjection == GAUSSCONFORMAL){
        map->ZoneNumber = getZone(sheet, map->Scale);
    }

    if (!cylindical){
        if (sheet->BNorthWestCoordinate > 0) {
          sheet->BNorthEastCoordinate = 85. * M_PI / 180.;
          sheet->BNorthWestCoordinate = 85. * M_PI / 180.;
          transformFromGeo(sheet->BNorthEastCoordinate, sheet->LNorthEastCoordinate,
                           sheet->XNorthEast, sheet->YNorthEast, hmap_tmp, map, map,
                            true);
          transformFromGeo(sheet->BNorthWestCoordinate, sheet->LNorthWestCoordinate,
                           sheet->XNorthWest, sheet->YNorthWest, hmap_tmp, map, map,
                            true);
        } else
        if (sheet->BSouthEastCoordinate < 0) {
            sheet->BSouthEastCoordinate = -85. * M_PI / 180.;
            sheet->BSouthWestCoordinate = -85.* M_PI / 180.;
            transformFromGeo(sheet->BSouthEastCoordinate, sheet->LSouthEastCoordinate,
                             sheet->XSouthEast, sheet->YSouthEast, hmap_tmp, map, map,
                             true);
            transformFromGeo(sheet->BSouthWestCoordinate, sheet->LSouthWestCoordinate,
                             sheet->XSouthWest, sheet->YSouthWest, hmap_tmp, map, map,
                             true);
        }
    }
}


HMAP SxfLoader::createMap(const QStringList &sxfFilePaths,
                          const QString &sxfFilePath, const QString &mapFilePath, const QString &mapFilePath_tmp,
                          const QString &rscFilePath, const QString &mapTitle,
                          MAPREGISTEREX* dest_map, LISTREGISTER* dest_sheet,
                          bool transformToPseudoMercator, HMAP &hmap_tmp, ConverterHandler &converterHandler,
                          int &recordNum, int maxListPerListCount, int &listPerListCount,
                          double &minY, double &maxY, HRSC &hrsc){
  QFile f_sxf(sxfFilePath);
#if QT_VERSION >= 0x040000
  QByteArray ba_sxfFilePath = sxfFilePath.toLatin1();
  const char* cc_sxfFilePath = ba_sxfFilePath.data();
  QByteArray ba_rscFilePath = rscFilePath.toLatin1();
  const char* cc_rscFilePath = ba_rscFilePath.data();
  QByteArray ba_mapFilePath = mapFilePath.toLatin1();
  const char* cc_mapFilePath = ba_mapFilePath.data();
  QByteArray ba_mapFilePath_tmp = mapFilePath_tmp.toLatin1();
  const char* cc_mapFilePath_tmp = ba_mapFilePath_tmp.data();
  QByteArray ba_mapTitle = mapTitle.toLatin1();
  const char* cc_mapTitle = ba_mapTitle.data();
  if (!f_sxf.open(QIODevice::ReadOnly)){
#else
  const char* cc_sxfFilePath = sxfFilePath.ascii();
  const char* cc_rscFilePath = rscFilePath.ascii();
  const char* cc_mapFilePath = mapFilePath.ascii();
  const char* cc_mapFilePath_tmp = mapFilePath_tmp.ascii();
  const char* cc_mapTitle = mapTitle.ascii();
  if (!f_sxf.open(IO_ReadOnly)){
#endif
      throw QString("Cann't open file %1").arg(sxfFilePath);
  }
  MAPREGISTEREX src_map;
  LISTREGISTER src_sheet;
  SXFPassport sxfPassport;
  HMAP hmap_dest = 0;
  HMAP hmap_src = 0;
  try {

      if (!readSxfPassport(f_sxf, &src_map, &src_sheet, &sxfPassport)) {
          hmap_src = openTmpMap(cc_sxfFilePath, cc_mapFilePath_tmp, cc_rscFilePath);
          map->GetMapInfoEx(hmap_src, 1, &src_map, &src_sheet);
          hmap_tmp = hmap_src;
      }
      if ((src_map.MaterialProjection != GAUSSCONFORMAL) &&
          (hmap_tmp == 0)){
/*
      #if QT_VERSION >= 0x040000
          QFileInfo fi(mapFilePath);
          QDir newMapDir = fi.absoluteDir();
          QString dirPath = newMapDir.absolutePath();
          if (!newMapDir.exists()){
            bool res = newMapDir.mkpath(dirPath);
            if (!res){
                qDebug()<<"Cann't create dir "<<newMapDir.absolutePath();
                return 0;
            }
          }
          QString  mapFilePath_tmp1 = dirPath + "_tmp1/tmp.map";
          QByteArray ba_mapFilePath_tmp1 = mapFilePath_tmp1.toLatin1();
          const char* cc_mapFilePath_tmp1 = ba_mapFilePath_tmp1.data();
      #else
          QFileInfo fi(mapFilePath);
          QDir newMapDir(fi.dirPath(true));
          QString dirPath = newMapDir.absPath();
          if (!newMapDir.exists()){
            bool res = newMapDir.mkdir(dirPath, true);
            if (!res){
                qDebug("Cann't create dir %s", newMapDir.absPath().ascii());
                return 0;
            }
          }
          QString  mapFilePath_tmp1 = dirPath + "_tmp1/tmp.map";
          const char* cc_mapFilePath_tmp1 = mapFilePath_tmp1.ascii();

      #endif
          HMAP hmap_tmp1 = map->CreateMapEx(cc_mapFilePath_tmp1, cc_rscFilePath, &src_map, &src_sheet);
          Logmap->LogAccess(hmap_tmp1, hmap_tmp1, 0);
          MAPREGISTEREX map1;
          LISTREGISTER sheet1;
          map->GetMapInfoEx(hmap_tmp1, 1, &map1, &sheet1);
*/
          HMAP hmap_tmp2 = openTmpMap(cc_sxfFilePath, cc_mapFilePath_tmp, cc_rscFilePath);
          hmap_tmp =  hmap_tmp2;
      }

      int list_src = 1;
      correctSheet(f_sxf, &src_map, &src_sheet, &sxfPassport, hmap_tmp, hmap_src, list_src);
      memcpy(dest_sheet, &src_sheet, sizeof(LISTREGISTER)); // Первичное заполнение dest_sheet

      if (dest_map->MaterialProjection == 0){ // если описатель целевой карты еще не заполнен
          memcpy(dest_map, &src_map, sizeof(MAPREGISTEREX)); // то копируем этот описатель из первого прочитанного листа
          if (transformToPseudoMercator){                    // но если нам нужен псевдо-Мерактор, то в заполненном описателе подменяем проекцию.
              buildMercatorMap(dest_map);
              dest_map->Scale = src_map.Scale * 2;           // Хак с масштабом нужен при большом расхождении исходных и конечных "метров", влияющем на
          }                                                  // попадание в диапазон масштабов отображения условных знаков
      }

      if (maxListPerListCount != 1) {
        int sxfFilePathsCount = sxfFilePaths.count();
        calcBorders(0, sxfFilePaths,
                  hmap_tmp, dest_map, dest_sheet,
                  transformToPseudoMercator, sxfFilePathsCount, minY, maxY);
        copyBorders(&src_sheet, dest_sheet);                // Границы листа - весь мир
      } else {
          if (!equalMaps(&src_map, dest_map)){
              transformBorderFromGeo(&src_sheet, hmap_tmp, &src_map, dest_map, transformToPseudoMercator);
        }
      }

     if (QFile::exists(ba_mapFilePath)) { // Вообще говоря, файла быть не должно (он должен быть удален ранее при отмене публикации),
                                           // но иногда этот файл удерживает какой-то процесс, что приводит к ошибке публикации
                                           // В этом случае попробуем просто открыть уже имеющийся файл
        qWarning("Обнаружен не удаленный ранее файл %s. Используем его", cc_mapFilePath) ;
        hmap_dest = map->OpenData(cc_mapFilePath, GENERIC_READ);
     } else {
        hmap_dest = map->CreateMapEx(cc_mapFilePath, cc_rscFilePath, dest_map, &src_sheet);
      //Logmap->LogAccess(hmap_dest, hmap_dest, 0);
        if (hmap_dest == 0){
          throw QString("Error in mapCreateMapEx");
        }
        hrsc = map->GetRscIdent(hmap_dest, hmap_dest);

        if ((cc_mapTitle != 0) && (strlen(cc_mapTitle) > 0)){
          strcpy(src_map.Name, cc_mapTitle);
        }

        bool useRecordNumberAsKey = (maxListPerListCount != 1);
        try {
          readSxfData(hmap_dest, 1, list_src, f_sxf, &src_map, &src_sheet, &sxfPassport, dest_map, transformToPseudoMercator,
                    hmap_tmp, hmap_src, converterHandler,
                    recordNum, 0., hrsc, useRecordNumberAsKey);
        } catch (QString message)  {
          map->CloseData(hmap_dest);
          throw message;
        }
     }
  } catch (QString message)  {
    f_sxf.close();

    if ((hmap_src != 0) && (hmap_src != hmap_tmp)){
      map->CloseData(hmap_src);
    }

    throw message;
  }
  f_sxf.close();

  if ((hmap_src != 0) && (hmap_src != hmap_tmp)){ // Если мы использовали исходную карту и как источник данных, и как преобразователь проекций,
    map->CloseData(hmap_src);               // то удалим ее позже
  }

  ++listPerListCount;
  return hmap_dest;
}

void SxfLoader::transformBorderFromGeo(LISTREGISTER* src_sheet, HMAP hmap_tmp, MAPREGISTEREX* src_map, MAPREGISTEREX* dest_map,
                                       bool transformToPseudoMercator){
    transformFromGeo(src_sheet->BNorthEastCoordinate, src_sheet->LNorthEastCoordinate, // hmap_tmp используется, если мы сохраняем исходную проекцию
                 src_sheet->XNorthEast, src_sheet->YNorthEast, hmap_tmp, src_map, dest_map, transformToPseudoMercator);  //например, при сшивке листов для пользователя
    transformFromGeo(src_sheet->BNorthWestCoordinate, src_sheet->LNorthWestCoordinate,
                 src_sheet->XNorthWest, src_sheet->YNorthWest, hmap_tmp, src_map, dest_map, transformToPseudoMercator); // src_map используется для получения
    transformFromGeo(src_sheet->BSouthEastCoordinate, src_sheet->LSouthEastCoordinate,                                           // исходного эллипсоида при преобразованиии
                 src_sheet->XSouthEast, src_sheet->YSouthEast, hmap_tmp, src_map, dest_map, transformToPseudoMercator); // системы координат
    transformFromGeo(src_sheet->BSouthWestCoordinate, src_sheet->LSouthWestCoordinate,
                 src_sheet->XSouthWest, src_sheet->YSouthWest, hmap_tmp, src_map, dest_map, transformToPseudoMercator);

    if (qAbs(src_sheet->LNorthEastCoordinate - src_sheet->LNorthWestCoordinate) > M_PI){
        if (src_sheet->LNorthEastCoordinate < 0){
            src_sheet->LNorthEastCoordinate = src_sheet->LNorthEastCoordinate + 2 * M_PI;
            transformFromGeo(src_sheet->BNorthEastCoordinate, src_sheet->LNorthEastCoordinate,
                         src_sheet->XNorthEast, src_sheet->YNorthEast, hmap_tmp, src_map, dest_map, transformToPseudoMercator);
        } else
        if (src_sheet->LNorthWestCoordinate < 0){
            src_sheet->LNorthWestCoordinate = src_sheet->LNorthWestCoordinate + 2 * M_PI;
            transformFromGeo(src_sheet->BNorthWestCoordinate, src_sheet->LNorthWestCoordinate,
                         src_sheet->XNorthWest, src_sheet->YNorthWest, hmap_tmp, src_map, dest_map, transformToPseudoMercator);
        }
    }

    if (qAbs(src_sheet->LSouthEastCoordinate - src_sheet->LSouthWestCoordinate) > M_PI){
        if (src_sheet->LSouthEastCoordinate < 0){
            src_sheet->LSouthEastCoordinate = src_sheet->LSouthEastCoordinate + 2 * M_PI;
            transformFromGeo(src_sheet->BSouthEastCoordinate, src_sheet->LSouthEastCoordinate,
                         src_sheet->XSouthEast, src_sheet->YSouthEast, hmap_tmp, src_map, dest_map, transformToPseudoMercator);
        } else
        if (src_sheet->LSouthWestCoordinate < 0){
            src_sheet->LSouthWestCoordinate = src_sheet->LSouthWestCoordinate + 2 * M_PI;
            transformFromGeo(src_sheet->BSouthWestCoordinate, src_sheet->LSouthWestCoordinate,
                         src_sheet->XSouthWest, src_sheet->YSouthWest, hmap_tmp, src_map, dest_map, transformToPseudoMercator);
        }
    }
}

HMAP SxfLoader::appendToMap(bool createNewList,
                            const QString &sxfFilePath, const QString &mapFilePath_tmp, const QString &rscFilePath,
                            HMAP hmap, int &list, int list_src,
                            MAPREGISTEREX* dest_map, LISTREGISTER* dest_sheet,
                            bool transformToPseudoMercator,
                            HMAP hmap_tmp, ConverterHandler &converterHandler,
                            int &recordNum, int maxListPerListCount, int &listPerListCount,
                            double minY, double maxY,
                            bool earthExtensionFlag, HRSC hrsc){
QFile f_sxf(sxfFilePath);
#if QT_VERSION >= 0x040000
  QByteArray ba_sxfFilePath = sxfFilePath.toLatin1();
  const char* cc_sxfFilePath = ba_sxfFilePath.data();
  QByteArray ba_rscFilePath = rscFilePath.toLatin1();
  const char* cc_rscFilePath = ba_rscFilePath.data();
  QByteArray ba_mapFilePath_tmp = mapFilePath_tmp.toLatin1();
  const char* cc_mapFilePath_tmp = ba_mapFilePath_tmp.data();
  if (!f_sxf.open(QIODevice::ReadOnly)){
#else
  const char* cc_sxfFilePath = sxfFilePath.ascii();
  const char* cc_rscFilePath = rscFilePath.ascii();
  const char* cc_mapFilePath_tmp = mapFilePath_tmp.ascii();
  if (!f_sxf.open(IO_ReadOnly)){
#endif
    throw QString("Cann't open file %1").arg(sxfFilePath);
  }
  MAPREGISTEREX src_map;
  LISTREGISTER src_sheet;
  SXFPassport sxfPassport;
  HMAP hmap_src = 0;
  try {
      if (!readSxfPassport(f_sxf, &src_map, &src_sheet, &sxfPassport)) {
          if (hmap_tmp != 0){
              map->CloseData(hmap_tmp);
          }
          hmap_src = openTmpMap(cc_sxfFilePath, cc_mapFilePath_tmp, cc_rscFilePath);
          map->GetMapInfoEx(hmap_src, 1, &src_map, &src_sheet);
          hmap_tmp = hmap_src;
      }
      correctSheet(f_sxf, &src_map, &src_sheet, &sxfPassport, hmap_tmp, hmap_src, list_src);

      double shiftL = 0;
      if (earthExtensionFlag){
          if (qAbs(maxY) > qAbs(minY)){
            if (qAbs((maxY - src_sheet.YNorthEast)/src_sheet.YNorthEast) > 0.01) return 1;
            shiftL = -2 * M_PI;
          } else {
            if (qAbs((minY - src_sheet.YNorthEast)/src_sheet.YNorthEast) > 0.01) return 1;
            shiftL = +2 * M_PI;
          }
          qDebug("shiftL = %0.2f", shiftL);

          int l = strlen(src_sheet.Nomenclature);
          char* nomenclature = new char[l + 7];
          strcpy(nomenclature, src_sheet.Nomenclature);
          strcat(nomenclature, "_shift");
          strcpy(src_sheet.Nomenclature, nomenclature);
          delete nomenclature;

          l = strlen(src_sheet.ListName);
          char* sheetName = new char[l + 7];
          memset(sheetName, 0, l);
          strcpy(sheetName, src_sheet.ListName);
          strcat(sheetName, "_shift");
          strcpy(src_sheet.ListName, sheetName);
          delete sheetName;

          l = strlen(src_sheet.FileName);
          char* fileName = new char[l + 7];
          memset(fileName, 0, l);
          strncpy(fileName, src_sheet.FileName, l - 4);
          strcat(fileName, "_shift");
          strcat(fileName, ".SXF");
          strcpy(src_sheet.FileName, fileName);
          delete fileName;
      }

      if (createNewList) {
        if (maxListPerListCount != 1) {
          copyBorders(&src_sheet, dest_sheet);                // Границы листа - весь мир
        } else {
            if (!equalMaps(&src_map, dest_map)){
              transformBorderFromGeo(&src_sheet, hmap_tmp, &src_map, dest_map, transformToPseudoMercator);
          }
        }
        if (shiftL != 0){
          shiftBorders(&src_sheet, shiftL,
                       hmap_tmp, &src_map, dest_map, transformToPseudoMercator);
        }

        ++list;
        long int res = map->CreateList(hmap, &src_sheet);
        if (res == 0){
          throw QString("Error in mapCreateList");
        }
      }

      bool useRecordNumberAsKey = (maxListPerListCount != 1);
    try {
        readSxfData(hmap, list, list_src, f_sxf, &src_map, &src_sheet, // sheet используется для получения имени листа при записи в журнал
                    &sxfPassport, dest_map, transformToPseudoMercator,
                    hmap_tmp, hmap_src, converterHandler, recordNum, shiftL, hrsc, useRecordNumberAsKey);
    } catch (QString message)  {
        map->CloseData(hmap);
        throw message;
    }
  } catch (QString message)  {
    f_sxf.close();

    if ((hmap_src != 0) && (hmap_src != hmap_tmp)){
      map->CloseData(hmap_src);
    }

    throw message;
  }
  f_sxf.close();

  if ((hmap_src != 0) && (hmap_src != hmap_tmp)){
    map->CloseData(hmap_src);
  }

  ++listPerListCount;
  return hmap;
}

void SxfLoader::appendEarthExtension(bool createNewList, const QStringList &sxfFilePaths,
               const QString &mapFilePath_tmp, const QString &rscFilePath,
               HMAP hmap, int &list,
               MAPREGISTEREX* dest_map, bool transformToPseudoMercator, HMAP hmap_tmp, ConverterHandler &converterHandler,
               int &recordNum, int maxListCount, int &listCount, double minY, double maxY, HRSC hrsc){
    qDebug("appendEarthExtension begin");
    int sxfFilePathCount = sxfFilePaths.count();
    LISTREGISTER dest_sheet;
    for (int j = 0; j < sxfFilePathCount; ++j){
       int list_src = j + 1;

#if QT_VERSION >= 0x040000
      QString sxfFilePath = sxfFilePaths.at(j);
#else
      QString sxfFilePath = *(sxfFilePaths.at(j));
#endif
      if (DEBUG > 0) qDebug("list=%d", j + 1);
#if QT_VERSION >= 0x040000
      if (DEBUG > 0) qDebug()<<"sxfFilePath = "<< sxfFilePath;
#else
      if (DEBUG > 0) qDebug("sxfFilePath = %s", sxfFilePath.ascii());
#endif
      createNewList = true;
      maxListCount = 1;
      recordNum = 0;
      appendToMap(createNewList,
                  sxfFilePath, mapFilePath_tmp, rscFilePath, hmap, list, list_src,
                  dest_map, &dest_sheet, transformToPseudoMercator, hmap_tmp, converterHandler,
                  recordNum, maxListCount, listCount, minY, maxY, true, hrsc);
    if (hmap == 0) break;
  }

}

void SxfLoader::readSxfData(HMAP hmap_dest, int list, int list_src,
                              QFile &fp, MAPREGISTEREX* mapReg, LISTREGISTER* sheetReg,
                              SXFPassport* sxfPassport,
                              MAPREGISTEREX* dest_map, bool transformToPseudoMercator,
                              HMAP hmap_tmp, HMAP hmap_src, ConverterHandler &converterHandler,
                              int &recordNum, double shiftL, HRSC hrsc, bool useRecordNumberAsKey){
      int recordCount;
      if (hmap_src == 0){
        recordCount = sxfPassport->recordCount;
      } else {
        recordCount = map->GetObjectCount(hmap_src, list_src);
      }
      if (DEBUG > 0) qDebug("recordCount=%d", recordCount);
      QString filePath = sheetReg->FileName;
      bool equalMapsFlag = equalMaps(mapReg, dest_map);

      for (int j = 0; j < recordCount; ++j) {
        HOBJ hobj_src;
        char* record;
        if (hmap_src == 0){
          hobj_src = 0;
#if QT_VERSION >= 0x040000
          qint64 pos  = fp.pos();
#else
          QIODevice::Offset pos = fp.at();
#endif
          long int recordLabel = readInt(fp);
          if (recordLabel != IDSXFRECORD) {
              throw QString("Wrong SXF structure in file %1").arg(filePath);
          }
          long int recordLength = readInt(fp);

          record = new char[recordLength + 1];
#if QT_VERSION >= 0x040000
          fp.seek(pos);
          fp.read(record, recordLength);
#else
          fp.at(pos);
          fp.readBlock(record, recordLength);
#endif
        } else {
            hobj_src = map->CreateObject(hmap_src, list_src, IDFLOAT2, 0);
            if (hobj_src == 0){
              error("mapCreateObject");
              continue;
            }
            int object = j + 1;
            HOBJ info = map->ReadObjectByNumber(hmap_src, hmap_src, hobj_src, list_src, object);
            if (info != hobj_src){
              error("mapReadObjectByNumber");
              map->FreeObject(hobj_src);
              continue;
            }
            record = 0;
        }

          try{
              ++recordNum;
              putInMap(hmap_dest, list, record, mapReg, sheetReg, // sheet используется для получения имени листа при записи в журнал
                       sxfPassport, dest_map, transformToPseudoMercator, hmap_tmp, hmap_src, hobj_src, converterHandler,
                       recordNum, shiftL, hrsc, equalMapsFlag, useRecordNumberAsKey);
              if (hobj_src != 0){
                map->FreeObject(hobj_src);
              }

          } catch(QString message){
              if (hobj_src == 0){
                delete record;
              }
              throw message;
          }
          if (hobj_src == 0){
            delete record;
        }
//          if (recordNum == 6) break;
      } // for (int j = 0; j < recordCount; ++j)
}

int SxfLoader::readInt(QFile &fp) {
    int val;
#if QT_VERSION >= 0x040000
    fp.read((char*)&val, 4);
#else
    fp.readBlock((char*)&val, 4);
#endif
    return val;
}

unsigned short SxfLoader::readUShort(QFile &fp, int *pbSuccess) {
    unsigned short val;
#if QT_VERSION >= 0x040000
    if (fp.read((char*)&val,2) != 2) {
#else
    if (fp.readBlock((char*)&val,2) != 2) {
#endif
        if (pbSuccess) *pbSuccess = false;
        return 0;
    }
    if (pbSuccess) *pbSuccess = true;
    return val;
}

double SxfLoader::getDouble(char* &p) {
    double val;
    memcpy(&val, p, sizeof(double));// 8
    p += sizeof(double);
    return val;
}

float SxfLoader::getFloat(char* &p) {
    float val;
    memcpy(&val, p, sizeof(float)); // 4
    p += sizeof(float);
    return val;
}

int SxfLoader::getInt(char* &p) {
    int val;
    memcpy(&val, p, sizeof(int)); // 4
    p += sizeof(int);
    return val;
}

unsigned char SxfLoader::getUChar(char* &p) {
    unsigned char val;
    memcpy(&val, p, sizeof(unsigned char)); // 1
    p += sizeof(unsigned char);
    return val;
}

unsigned short SxfLoader::getUShort(char* &p) {
    unsigned short val;
    memcpy(&val, p, sizeof(unsigned short));  // 2
    p += sizeof(unsigned short);
    return val;
}

char* SxfLoader::getText(char* &p, int textLength) {
    char* val = new char[textLength + 1];
    strcpy(val, p);
    p += textLength;
    return val;
}

void SxfLoader::putInMap(HMAP hmap_dest, int list,
                         char* record, MAPREGISTEREX* mapReg,  LISTREGISTER* sheetReg,
                         SXFPassport* sxfPassport,
                         MAPREGISTEREX* dest_mapReg, bool transformToPseudoMercator,
                         HMAP hmap_tmp, HMAP /*hmap_src*/, HOBJ hobj_src, ConverterHandler &converterHandler,
                         int recordNum, double shiftL, HRSC hrsc, bool equalMapsFlag, bool useRecordNumberAsKey){
    int polyCount;
    int excode;
    int local;
    int objectNum;
    int pointCount0 = 0;
    int metricElementType;
    int metricElementSize = 0;
    int metricRecordFormat;
    int flag3d;
    int textFlag;
    int semanticAmount;
    int semanticFlag;
    int drawCount;
    int drawFlag;
//    int abridge;
//    int botScale;
//    int topScale;
//    int limit;
    int recordLength;
    int metricLength;
    int kind;
    int pointCount1 = 0;
    int sxfHeadSize;
//    int scaledFlag;
//    int pressFlag;
//    int splineFlag;
    char* pos;

    if (hobj_src == 0) {
      recordLength = SXF_RECORD(RecordLength);
      metricLength = SXF_RECORD(MetricLength);
      polyCount = SXF_RECORD(SubObjectNumber) + 1;
      excode  = SXF_RECORD(ClassificalCode);
      local = SXF_RECORD(Local);
      objectNum = SXF_RECORD(ObjectNumber);
      pointCount0 = SXF_RECORD(PointMetricNumber);
      metricElementType = SXF_RECORD(MetricElementType);
      metricElementSize = SXF_RECORD(MetricElementSize);
      flag3d = SXF_RECORD(NotationDimension);
      if (!flag3d){
  //      if (metricElementType == 0) {
  //          if (metricElementSize == 0) {
  //            kind = IDSHORT2; //  0x7FFF7FFF
  //          } else {
  //            kind = IDLONG2; //  0x7FFE7FFE
  //          }
  //      } else  {
            if (metricElementSize == 0) {
              kind = IDFLOAT2; //  0x7FFD7FFD
            } else {
              kind = IDDOUBLE2; //  0x7FFC7FFC
            }
  //      }
    } else {
  //      if (metricElementType == 0) {
  //          if (metricElementSize == 0) {
  //            kind = IDSHORT3; //  0x7FFB7FFB
  //          } else {
  //            kind = IDLONG3; //  0x7FFA7FFA
  //          }
  //      } else {
            if (metricElementSize == 0) {
              kind = IDFLOAT3; //  0x7FF97FF9
            } else {
              kind = IDDOUBLE3; //  0x7FF87FF8
            }
  //      }
      };
  //    kind = IDBAD     = 0x7FF87FF7  //

      metricRecordFormat = SXF_RECORD(MetricRecordFormat);
      textFlag = SXF_RECORD(MetricWithTextFlag);
      semanticAmount = 0;
      semanticFlag = SXF_RECORD(SemanticOccurrence);
      drawCount = 0;
      drawFlag = SXF_RECORD(OrientObjectFlag);
//      abridge = SXF_RECORD(Abridge);
//      botScale = SXF_RECORD(Bot);
//      topScale =  SXF_RECORD(Top);
//      limit = SXF_RECORD(Limit);
      if (version == 3){
         sxfHeadSize =sizeof (SXFHEAD3);
         pointCount1 = 0;
//         scaledFlag = 0;
//         splineFlag = 0;
      } else{
         sxfHeadSize =sizeof (SXFHEAD4);
         pointCount1 = ((SXFHEAD4*)(record))->PointMetricNumber1;
//         scaledFlag = ((SXFHEAD4*)(record))->ScaledFlag;
//         pressFlag = 0;
//         splineFlag = ((SXFHEAD4*)(record))->SplineFlag;
      }

      pos = (char*) record;
      pos += sxfHeadSize;
    } else {
        recordLength = 0;
        metricLength = 0;
        polyCount = map->PolyCount(hobj_src);
        excode  = map->ObjectExcode(hobj_src);
        local = map->ObjectLocal(hobj_src);
        objectNum = map->ObjectKey(hobj_src);
        kind = map->GetObjectKind(hobj_src);
        if ((kind == 0) ||
            (polyCount == 0)) {
            qDebug("Wrong data:");
            qDebug("recordNum=%d", recordNum);
            qDebug("objectNum=%d", objectNum);
            qDebug("polyCount=%d", polyCount);
            qDebug("kind=%d\n", kind);

            return;
        }
        pointCount0 = 0;
        metricRecordFormat = 0;
        flag3d = map->IsObject3D(hobj_src);
        textFlag = ((local == LOCAL_TITLE) || (local == LOCAL_MIXED));
        semanticAmount = map->SemanticAmount(hobj_src);
        semanticFlag = semanticAmount > 0;
        drawCount = map->DrawCount(hobj_src);
        drawFlag = drawCount > 0;
  //      abridge = ;
  //      botScale = map->ObjectBottomScale(hobj_src);
  //      topScale = map->ObjectTopScale(hobj_src);
  //      limit = ;
  //      scaledFlag = map->GetObjectScale(hobj_src);
  //      pressFlag = map->GetObjectPress(hobj_src);
  //      splineFlag = map->GetObjectSpline(hobj_src);
        pos = 0;
    }
    int key;
    if (useRecordNumberAsKey){
       key = recordNum;
    } else {
       key = objectNum;
   }

//    if (objectNum == 15527) {
//        objectNum +=1;
//        objectNum -=1;
//    }

    const char* c_kind;
    switch (kind){
    case IDSHORT2: //  0x7FFF7FFF
        c_kind = "IDSHORT2"; break;
    case IDLONG2: //  0x7FFE7FFE
        c_kind = "IDLONG2"; break;
    case IDFLOAT2: //  0x7FFD7FFD
        c_kind = "IDFLOAT2"; break;
    case IDDOUBLE2: //  0x7FFC7FFC
        c_kind = "IDDOUBLE2"; break;
    case IDSHORT3: //  0x7FFB7FFB
        c_kind = "IDSHORT3"; break;
    case IDLONG3: //  0x7FFA7FFA
        c_kind = "IDLONG3"; break;
    case IDFLOAT3: //  0x7FF97FF9
        c_kind = "IDFLOAT3"; break;
    case IDDOUBLE3: //  0x7FF87FF8
        c_kind = "IDDOUBLE3"; break;
    default:        //0x7FF87FF7  //
        c_kind = "IDBAD";
    }

    int sourceProjection = 0;
    int ellipsoide = 0;
    int zone = 0;
    int destProjection = 0;
    int destEllipsoide = 0;
    int destZone = 0;

    if (mapReg != NULL) {
      sourceProjection = mapReg->MaterialProjection;
      ellipsoide = mapReg->EllipsoideKind;
      zone = mapReg->ZoneNumber;
      destProjection = dest_mapReg->MaterialProjection;
      destEllipsoide = dest_mapReg->EllipsoideKind;
      destZone = dest_mapReg->ZoneNumber;
    }

    int res;

    if (DEBUG > 1) qDebug("\n  list=%d", list);
    if (DEBUG > 1) qDebug("  nom=%s", sheetReg->Nomenclature);
    if (DEBUG > 1) qDebug("  objectNum=%d", objectNum);
    if (DEBUG > 1) qDebug("  key=%d", key);
    if (DEBUG > 1) qDebug("  excode=%d", excode);
    if (DEBUG > 1) qDebug("  kind=%s", c_kind);
    if (DEBUG > 1) qDebug("  local=%d", local);
    if (DEBUG > 1) qDebug("  polyCount=%d", polyCount);

    int attemptCount = 0;
    int maxAttemptCount = 1;
    char* pos0 = pos;

    bool errorFlag;
    bool appendPointError;
    do{
      errorFlag = false;
      appendPointError = false;
      pos = pos0;
      HOBJ newHobj = 0;

      if (hmap_dest != 0) {

        if (excode){
          if (!map->GetRscObjectsCount(hrsc, excode, local)) {
            if (local == 0){
                local = 1;
            }
            if (!map->GetRscObjectsCount(hrsc, excode, local)){
                errorFlag = true;
//              error(QString("mapGetRscObjectsCount(%1, %2) = 0").arg(excode).arg(local));
            }
          }
        }

      if (!errorFlag){
        newHobj = map->CreateObject(hmap_dest, list, kind, 0);
        if (newHobj == 0){
          error("mapCreateObject:");
          return;
        }

        if (!drawFlag) {
          res = map->RegisterObject(newHobj, excode, local);
        } else {
            long int segment = 255;
            res = map->RegisterDrawObject(newHobj, segment, local);
        }
        if (res == 0){
          errorFlag = true;
          error("mapRegisterObject failed");
          map->FreeObject(newHobj);
        }

        res = map->SetObjectListNumber(newHobj, list);
        if (res == 0){
                error("mapSetObjectListNumber:");
              map->FreeObject(newHobj);
              return;
        }
        map->SetObjectKind(newHobj, kind);
        res = map->SetObjectKey(newHobj, key);
        if (res == 0){
              error("mapSetObjectKey:");
              map->FreeObject(newHobj);
              return;
        }

//      if (flag3d){
//        int heightType = 0;
//        map->SetHeightType(newHobj, heightType);
//      }
      }
    }

    int subject = 0;
    int pntCount = 0;
    for (int sbj = 0; sbj < polyCount; ++sbj) {
        if ((hmap_dest != 0) && (sbj != 0) && !errorFlag){
          if (pntCount > MAX_POINT_COUNT_PER_COMMIT){
            pntCount = 0;
            res = map->CommitObject(newHobj);
            if (res == 0){
              error("mapCommitObject");
            }
            map->FreeObject(newHobj);
            newHobj = map->CreateObject(hmap_dest, list, kind, 0);
            newHobj = map->SeekObjectInList(hmap_dest, hmap_dest, newHobj, list, key);
          }

          map->CreateSubject(newHobj);
          ++subject;
        }

        int pointCount = 0;
        if (hobj_src == 0){
          if (version == 4) {
            if (sbj == 0) {
                if (pointCount0 == 65535) {
                    pointCount = pointCount1;
                } else {
                    pointCount = pointCount0;
                }
            } else {
                pos += 2;
                pointCount = getUShort(pos);
            }
          } else {
            pointCount = pointCount0;
          }
        } else {
          pointCount = map->PointCount(hobj_src, sbj);
        }

        if (DEBUG > 2) qDebug("    pointCount=%d", pointCount);
        if (pointCount == 0) {
//                error("pointCount=0");
            return;
        }

        double prev_l=0;
        int currSubject = subject;
        int n_point = 0;
        double x0 = 0;
        double y0 = 0;
        double x;
        double y;
        for (int pointNumber = 1; pointNumber < pointCount+1; ++pointNumber) {
            double h = 0;
            if (hobj_src == 0){
              if (metricElementType == 0) {
                if (metricElementSize == 0) { // short
                    x = getUShort(pos);
                    y = getUShort(pos);
                } else { // int
                    x = getInt(pos);
                    y = getInt(pos);
                }
              } else {
                if (metricElementSize == 0) { // float
                    x = getFloat(pos);
                    y = getFloat(pos);
                } else { // double
                    x = getDouble(pos);
                    y = getDouble(pos);
                }
              }
              sxfPassport->recalcCoordinates(x, y);
              if (pointNumber == 1) {
                  x0 = x;
                  y0 = y;
              } else
              if (metricRecordFormat == 1) {
                  x += x0;
                  y += y0;
              }
              if (flag3d == 1) { // 3d
                  if (metricElementSize == 0) { // float
                      h = getFloat(pos);
                  } else { // double
                      h = getDouble(pos);
                  }
              }
            } else {
              x = map->XPlane(hobj_src, pointNumber, sbj);
              y = map->YPlane(hobj_src, pointNumber, sbj);
              if (flag3d == 1) { // 3d
                  h = map->HPlane(hobj_src, pointNumber, sbj);
              }
            }

            if (DEBUG > 3) qDebug("        x=%0.8f y=%0.8f", x, y);
            if (flag3d == 1) { // 3d
                if (DEBUG > 3) qDebug("        h=%0.8f", h);
            }

            double newX;
            double newY;
            double b = x;
            double l = y;
            if (!equalMapsFlag){
/***************************************************************************************/

              if (sxfPassport->planeUnit == 0) {
                if (sourceProjection == GAUSSCONFORMAL) {
                  gk2BL(x, y, &b, &l, zone);
                } else {
                  map->PlaneToGeo(hmap_tmp, &b, &l);
                }
              } else
              if (sxfPassport->planeUnit == 65) {
                  b *= M_PI / 180.;
                  l *= M_PI / 180.;
              }
              if (b > M_PI_2) {
                  b = M_PI_2;
              } else
              if (b < -M_PI_2) {
                  b = -M_PI_2;
              }
              if (l > M_PI){
                  l = M_PI;
              } else
              if (l < -M_PI){
                  l = -M_PI;
              }
              if (DEBUG > 3) qDebug("        b =%0.8f l =%0.8f", b, l);

              if (ellipsoide != destEllipsoide) {
                transformCRS(b, l, h, ellipsoide, destEllipsoide);
              }
              l += shiftL;

              if ((hmap_dest != 0) &&
                  (!errorFlag) &&
                  (pointNumber > 1) &&
                  (qAbs(l - prev_l) > M_PI)) {
                int prevSubject;
                int nextSubject;
                if (currSubject == subject){
//                    map->CreateSubject(newHobj);
                    ++currSubject;
                    prevSubject = subject;
                    nextSubject = currSubject;
                } else {
                    prevSubject = currSubject;
                    nextSubject = subject;
                    currSubject = subject;
                }
                double l_PI = M_PI;
                if (prev_l < 0){
                  l_PI = -M_PI;
                }

                if (destProjection == GAUSSCONFORMAL){
                    bl2GK(b, l_PI, &newX, &newY, destZone);
                } else
                if (transformToPseudoMercator){
                    bl2PseudoMercator(b, l_PI, &newX, &newY);
                } else{
                    newX = b;
                    newY = l_PI;
                    map->GeoToPlane(hmap_dest, &newX, &newY);
                }
                
                if (prevSubject == subject) {
                  res = map->AppendPointPlane(newHobj, newX, newY, prevSubject);
                  if (flag3d == 1){
                    map->SetHPlane(newHobj, h, pointNumber, prevSubject);
                  }
                  ++pntCount;
                }

                if (destProjection == GAUSSCONFORMAL){
                    bl2GK(b, -l_PI, &newX, &newY, destZone);
                } else
                if (transformToPseudoMercator){
                    bl2PseudoMercator(b, -l_PI, &newX, &newY);
                } else{
                    newX = b;
                    newY = -l_PI;
                    map->GeoToPlane(hmap_dest, &newX, &newY);
                }

                if (nextSubject == subject) {
                  res = map->AppendPointPlane(newHobj, newX, newY, nextSubject);
                  if (flag3d == 1){
                    map->SetHPlane(newHobj, h, pointNumber, nextSubject);
                  }
                }
              }
              ++pntCount;

              if (destProjection == GAUSSCONFORMAL){
                  bl2GK(b, l, &newX, &newY, destZone);
              } else
              if (transformToPseudoMercator){
                  bl2PseudoMercator(b, l, &newX, &newY);
              } else {
                  newX = b;
                  newY = l;
                  map->GeoToPlane(hmap_dest, &newX, &newY);
               }
              if (DEBUG > 3) qDebug("        newX=%0.8f newY=%0.8f", newX, newY);

/***************************************************************************************/
            }  else {
              newX = x;
              newY = y;
            }

            if (hmap_dest == 0) {
                if (sheetReg->XNorthEast < newX) sheetReg->XNorthEast = newX; // xmax
                if (sheetReg->YNorthEast < newY) sheetReg->YNorthEast = newY; // ymax
                if (sheetReg->XNorthWest < newX) sheetReg->XNorthWest = newX; // xmax
                if (sheetReg->YNorthWest > newY) sheetReg->YNorthWest = newY; // ymin
                if (sheetReg->XSouthEast > newX) sheetReg->XSouthEast = newX; // xmin
                if (sheetReg->YSouthEast < newY) sheetReg->YSouthEast = newY; // ymax
                if (sheetReg->XSouthWest > newX) sheetReg->XSouthWest = newX; // xmin
                if (sheetReg->YSouthWest > newY) sheetReg->YSouthWest = newY; // ymin

              ++n_point;
              continue;
            }
            if (errorFlag){
              ++n_point;
              continue;
            }

            if (currSubject == subject) {
              res = map->AppendPointPlane(newHobj, newX, newY, currSubject);
              ++pntCount;
              if (res == 0){
                 appendPointError = true;
                 errorFlag = true;
                 error("mapAppendPointPlane:");
                  qDebug("           list=%d", list);
                  qDebug("           nom=%s", sheetReg->Nomenclature);
                  qDebug("           kind=%s", c_kind);
                  qDebug("           excode=%d", excode);
                  qDebug("           local=%d", local);
                  qDebug("           objectNum=%d", objectNum);
                  qDebug("           key=%d", key);
                  qDebug("           subject=%d", sbj);
//                  qDebug("           currSubject=%d", currSubject);
                  qDebug("           pointCount=%d", pointCount);
                  qDebug("           pointNumber=%d", pointNumber);
                  qDebug("           x=%0.8f y=%0.8f", x, y);
                  qDebug("           newX=%0.8f newY=%0.8f", newX, newY);
                  if (flag3d){
                    qDebug("           h=%0.8f", h);
                  }
                  map->DeleteSubject(newHobj, currSubject);
                  qDebug("Subject %d deleted", currSubject);
                  --currSubject;
                  --subject;

  //                break;
              }
              if (flag3d){
                map->SetHPlane(newHobj, h, pointNumber, currSubject);
              }
            }
            prev_l = l;

            ++n_point;
        } // for (int number = 1; number<=pointCount; ++number)        

        if (n_point < pointCount) {
            error("n_point < pointCount");
//            break;
        }

        if (hmap_dest == 0) {
          continue;
        }

        if (textFlag != 0) {
          char* text_out =  new char[4096];
          text_out[0] = 0;

          char* text;
          char* pos0;
          int textLength;
          if (hobj_src == 0){
            textLength = getUChar(pos);
            pos0 = pos;
            text = getText(pos, textLength);
            pos += 1; // \0
          } else {
            textLength = 0;
            text = new char[2048] ;
            map->GetText(hobj_src, text, 2047, sbj);
            pos0 = 0;
          }
          strcpy(text_out, text);
          delete [] text;

          int realTextLength = strlen(text_out);

          int horizontalAlign =  0;
          int verticalAlign =  0;
          if (hobj_src == 0){
            if ((realTextLength != 0) &&
                (realTextLength < textLength)){

                pos0 += realTextLength + 1;
                int align = getUChar(pos0);
                switch (align){
                  case 20:
                    horizontalAlign =  FA_LEFT;
                    verticalAlign =  FA_TOP;
                    break;
                case 21:
                    horizontalAlign =  FA_RIGHT;
                    verticalAlign =  FA_TOP;
                    break;
                case 22:
                    horizontalAlign =  FA_CENTER;
                    verticalAlign =  FA_TOP;
                    break;
                case 23:
                    horizontalAlign =  FA_LEFT;
                    verticalAlign =  FA_MIDDLE;
                    break;
                case 24:
                    horizontalAlign =  FA_RIGHT;
                    verticalAlign =  FA_MIDDLE;
                    break;
                case 25:
                    horizontalAlign =  FA_CENTER;
                    verticalAlign =  FA_MIDDLE;
                    break;
                case 26:
                    horizontalAlign =  FA_LEFT;
                    verticalAlign =  4;// FA_BASELINE;
                    break;
                case 27:
                    horizontalAlign =  FA_RIGHT;
                    verticalAlign =  4;
                    break;
                case 28:
                    horizontalAlign =  FA_CENTER;
                    verticalAlign =  4;
                    break;
                case 29:
                    horizontalAlign =  FA_LEFT;
                    verticalAlign =  FA_BOTTOM;
                    break;
                case 30:
                    horizontalAlign =  FA_RIGHT;
                    verticalAlign =  FA_BOTTOM;
                    break;
                case 31:
                    horizontalAlign =  FA_CENTER;
                    verticalAlign =  FA_BOTTOM;
                    break;
                }
              }
            } else {
              horizontalAlign =  map->GetTextHorizontalAlign(hobj_src, sbj);
              verticalAlign =  map->GetTextVerticalAlign(hobj_src, sbj);
            }

            if (((local == LOCAL_TITLE) || (local == LOCAL_MIXED)) &&
              (realTextLength > 0)){
              if (hobj_src == 0){
#ifdef Q_OS_LINUX
                int semanticType;
                switch (sxfPassport->encodingFlag){
                case 0: semanticType = 0; break;   //  "DOS"
                case 1: semanticType = 126; break; //  "WINDOWS-1251"
                case 2: semanticType = -1; break;  //  "KOI8-R"
                default:  semanticType = 0;
                }
                if (text_out != NULL) {
                      char* s = convertToKOI8R(text_out, semanticType = 126, objectNum, converterHandler);
                      if (s == NULL){
//                          break;
                      }
                      delete text_out;
                      text_out = s;
                }
#endif
              }
            if (text_out != NULL && !errorFlag){
              if (DEBUG > 2) qDebug("        text[%d]=%s", textLength, text_out);
              res = map->PutText(newHobj, text_out, subject);
              if (res == 0){
                error("mapPutText:");
                qDebug("           list=%d", list);
                qDebug("           nom=%s", sheetReg->Nomenclature);
                qDebug("           kind=%s", c_kind);
                qDebug("           excode=%d", excode);
                qDebug("           local=%d", local);
                qDebug("           objectNum=%d", objectNum);
                qDebug("           key=%d", key);
                qDebug("           polyCount=%d", polyCount);
                qDebug("           textLength =%d subject =%d", textLength, subject);
                delete text_out;
                continue;
              } else {
                if (horizontalAlign != 0) {
                  map->PutTextHorizontalAlign(newHobj, horizontalAlign, subject);
                }
                if (verticalAlign !=0) {
                  map->PutTextVerticalAlign(newHobj, verticalAlign, subject);
                }
              }
            }
          }
          delete text_out;
       }

    } // for (int subject = 0; subject < polyCount; ++subject)

    if (hmap_dest == 0) {
      return;
    }

    IMGDRAW* imgDraw = NULL;
    if (drawFlag == 1){
        imgDraw = (IMGDRAW*) pos;
        pos += imgDraw->Length;
    }

    bool hasMeteoData = false;
    if (semanticFlag == 1) {
        int semanticSize = 0;
        int semanticIndex = 0;
        int semanticSize0;
        if (hobj_src == 0)  {
            semanticSize0 = recordLength - sxfHeadSize - metricLength;
            if (semanticSize0 < 0) {
                throw QString("Wrong structure of record in file %1").arg(sheetReg->FileName);
            }
        } else {
            semanticSize0 = 0;
        }
            while ((semanticSize < semanticSize0) ||
                   (semanticIndex < semanticAmount)){
                int semanticCode;
                int semanticType;
                int textLength;
                char* text_out = 0;
                if (hobj_src == 0)  {
                  semanticCode = getUShort(pos);
                  if (semanticCode == 33002) {
                      hasMeteoData = true;
                  }
                  semanticType = getUChar(pos);
                  textLength = getUChar(pos);
                  switch (semanticType) {
                      case 0:
                      case 126:
                      case 127:
                      {
                          char* textValue = getText(pos, textLength);
                          pos += 1;
                          text_out = new char[textLength + 1];
                          strcpy(text_out, textValue);
                          delete [] textValue;
                          semanticSize += textLength + 1 + 4;

  #ifdef Q_OS_LINUX
         char* s = convertToKOI8R(text_out, semanticType, objectNum, converterHandler);
         if (s == NULL){
  //           break;
         } else {
             textLength = strlen(s);
         }
         if (text_out) {
           delete text_out;
         }
         text_out = s;
  #endif
                          break;
                      }
                      case 1:
                      case 2:
                      case 4:
                      case 8:
                      {
                          QString v;
                          switch (semanticType) {
                          case 1:
                            {
                              char intValue = getUChar(pos);
                              if (textLength != 0) {
                                intValue *= (int) pow(10, textLength);
                              }
                              semanticSize += 1 + 4;
                              v = QString::number(intValue);
                              break;
                            }
                          case 2:
                            {
                              short intValue = getUShort(pos);
                              if (textLength != 0) {
                                  intValue *= (int) pow(10, textLength);
                              }
                              semanticSize += 2 + 4;
                              v = QString::number(intValue);
                              break;
                            }
                          case 4:
                            {
                              int intValue = getInt(pos);
                              if (textLength != 0) {
                                intValue *= (int) pow(10, textLength);
                              }
                              semanticSize += 4 + 4;
                              v = QString::number(intValue);
                              break;
                            }
                          case 8:
                            {
                              double doubleValue = getDouble(pos);
                              v = QString::number(doubleValue);
                              semanticSize += 8 + 4;
                              break;
                            }
                          } // switch (semanticType)
#if QT_VERSION >= 0x040000
                          QByteArray v_ba = v.toLatin1();
                          const char* c_v = v_ba.data();
#else
                          const char* c_v = v.ascii();
#endif
                          int valLength = strlen(c_v);
                          text_out = new char[valLength + 1];
                          strcpy(text_out, c_v);
                          textLength = valLength;
                          break;
                        } // case 1, 2, 4, 8
                        default:
                        {
                          pos += semanticSize0 - semanticSize;
                          semanticSize = semanticSize0;
                        }
                      } // switch (semanticType)
                } else {
                  int semanticNumber = semanticIndex + 1;
                  ++semanticIndex;
                  semanticCode = map->SemanticCode(hobj_src, semanticNumber);
                  if (semanticCode == 33002) {
                      hasMeteoData = true;
                  }
                  semanticType = map->GetRscSemanticTypeByCode(hrsc, semanticCode);
                  text_out = new char[256];
                  map->SemanticValue(hobj_src, semanticNumber, text_out, 255);
                  textLength = strlen(text_out);
                }

                if (DEBUG > 2) qDebug("    semanticCode=%d", semanticCode);
                if (DEBUG > 2) qDebug("    semanticType=%d", semanticType);
                if (DEBUG > 2) qDebug("    textLength=%d", textLength);

                if (!errorFlag) {
                   res = map->AppendSemantic(newHobj, semanticCode, text_out, textLength);
                }
                delete [] text_out;
            } // while (semanticSize < semanticSize0)

    } // if (semanticFlag == 1)

    if (imgDraw){
        pos = (char*) imgDraw;
        pos += sizeof(IMGDRAW) - sizeof(IMGDECOR) - sizeof(ULONG);
        if (imgDraw->Ident != 0x7FFF7FFE) {
            return;
        };
        drawCount = imgDraw->Count;

        int n_draw = 0;
        for (int number = 1; number <= drawCount; ++number) {
            int drawImage;
            const char* parm;
            int drawLength;
            if (hobj_src != 0) {
              drawImage = map->DrawImage(hobj_src, number);
              parm = map->DrawParameters(hobj_src, number);
              drawLength = map->DrawLength(hobj_src, number);
            } else {
                IMGDECOR* imgDecor = (IMGDECOR*) pos;
                drawLength = imgDecor->Length;
                drawImage = imgDecor->Number;
                parm = pos + sizeof(IMGDECOR);
                pos += drawLength;
            }

            const char* parm1;
            if (hasMeteoData && (drawImage == IMG_VECTOREX)) {
              parm1 = substituteMeteoSymbols(parm, hrsc);
            } else {
              parm1 = parm;
            }

            if (DEBUG > 2) qDebug("drawImage=%d", drawImage);
          if (DEBUG > 2) qDebug("drawLength=%d", drawLength);
          res = map->AppendDraw(newHobj, drawImage, parm1);
          if (parm1 != parm) {
              delete[] parm1;
          }
          if (res == 0){
            error("mapAppendDraw:");
            continue;
          }
          ++n_draw;
        }
        if (n_draw < drawCount){
          map->FreeObject(newHobj);
          continue;
        }
    }

    if (!errorFlag){
      res = map->CommitObject(newHobj);
      if (res == 0){
        error("mapCommitObject:");
        qDebug("       list=%d", list);
        qDebug("       nom=%s", sheetReg->Nomenclature);
        qDebug("       kind=%s", c_kind);
        qDebug("       excode=%d", excode);
        qDebug("       local=%d", local);
        qDebug("       objectNum=%d", objectNum);
        qDebug("       key=%d", key);
        qDebug("       polyCount=%d", polyCount);
//      qDebug("       semanticAmount=%d", semanticAmount);
//      qDebug("       drawCount=%d", drawCount);

        map->FreeObject(newHobj);
        return;
      }
    }
    map->FreeObject(newHobj);

    ++attemptCount;
  } while (appendPointError && (attemptCount < maxAttemptCount));
  if (appendPointError && (attemptCount < maxAttemptCount))  {
      qDebug("attemptCount == maxAttemptCount");
  }
}

#ifdef Q_OS_LINUX
char* SxfLoader::convertToKOI8R(char* text_out, int semanticType, int number, ConverterHandler &converterHandler){

    size_t len_src = strlen(text_out);
    size_t len_dst = 2*len_src;
    iconv_t iconv_cd = converterHandler.get(semanticType);
    char* text_dst = new char[len_dst + 1];
    memset(text_dst, 0, len_dst);
    if (iconv_cd == 0) {
        strcpy(text_dst, text_out);
        return text_dst;
    }
    char* value_src = text_out;
    char* value_dst = text_dst;
    long int res = iconv(iconv_cd, &value_src, &len_src,
                             &value_dst, &len_dst);
    if (res == -1){
        switch (errno){
        case E2BIG:
          qDebug(qPrintable(QString("Error in semantic convertion to koi8: number=%1 errno=E2BIG").arg(number)));
          break;
        case EILSEQ:
          qDebug(qPrintable(QString("Error in semantic convertion to koi8: number=%1 errno=EILSEQ").arg(number)));
            break;
        case EINVAL:
          qDebug(qPrintable(QString("Error in semantic convertion to koi8: number=%1 errno=EINVAL").arg(number)));
            break;
        default:
          qDebug(qPrintable(QString("Error in semantic convertion to koi8: number=%1 errno=%2").arg(number).arg(errno)));
        }
        return NULL;
    }
//    valueLength = strlen(text_dst);
//    delete text_out;

    return text_dst;
}
#endif

ConverterHandler::ConverterHandler(){
    iconv_cd_1251 = 0;
    iconv_cd_dos = 0;
    iconv_cd_utf8 = 0;
    iconv_cd_koi8r = 0;
}

iconv_t ConverterHandler::get(int semanticType){
#ifdef Q_OS_LINUX
    switch (semanticType) {
    case 0: {
        if (iconv_cd_dos == 0){
            iconv_cd_dos = iconv_open("KOI8-R", "866");
        }
        return iconv_cd_dos;
    }
    case 126: {
        if (iconv_cd_1251 == 0){
            iconv_cd_1251 = iconv_open("KOI8-R", "WINDOWS-1251");
        }
        return iconv_cd_1251;
    }
    case 127: {
        if (iconv_cd_utf8 == 0){
            iconv_cd_utf8 = iconv_open("KOI8-R", "UTF-8");
        }
        return iconv_cd_utf8;
    }
    default: return 0;
    }
#else
  return 0;
#endif
}

void ConverterHandler::closeAll(){
#ifdef Q_OS_LINUX
    if (iconv_cd_1251 != 0) iconv_close(iconv_cd_1251);
    if (iconv_cd_dos != 0) iconv_close(iconv_cd_dos);
    if (iconv_cd_utf8 != 0) iconv_close(iconv_cd_utf8);
    if (iconv_cd_koi8r != 0) iconv_close(iconv_cd_koi8r);
#endif
}
