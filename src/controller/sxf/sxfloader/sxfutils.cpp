#include <QFile>
#include <QDir>
#include <QFileInfo>
#include <QDataStream>
#include <math.h>

#if QT_VERSION >= 0x040000
#include <QDebug>
#endif

#include "sxfLoader.h"
#include "mapLoader.h"

#include "maptype.h"
#include "mapapi.h"
#include "vecexapi.h"
#include "transform_crs.h"
#include "sxfutils.h"
#include "gauss_kruger.h"

#include "global.h"

//#include "maplist.h"
//#include "sitlist.h"
//#include "seeklist.h"
//#include "rsclist.h"
//#include "loglist.h"
//#include "maptrans.h"

//extern MAPAPILIST ApiList;
//extern SITAPILIST SitApiList;
//extern SEEKAPILIST SeekApiList;
//extern RSCAPILIST RscApiList;
//extern LOGAPILIST LogApiList;

#define QABS(x) (((x)<0)?-(x):x)

double qMin(double a, double b) { return (a < b) ? a : b; }

double M_2PI = 2 * M_PI;

extern int DEBUG; // 1 - file param; 2 - object param; 3 - object details; 4 - xy

void log(const QString & message, int logLevel){
#if QT_VERSION >= 0x040000
    qDebug()<<message;
#else
    qDebug("%s", message.ascii());
#endif
}

void info(const QString & message){
//    log(QString("INFO: %1").arg(message), 0);
#if QT_VERSION >= 0x040000
    qInfo()<<message;
#else
    qInfo("%s", message.ascii());
#endif
}

void error(const QString & message){
//  log(QString("ERROR: %1").arg(message), -1);
#if QT_VERSION >= 0x040000
    qCritical()<<message;
#else
    qCritical("%s", message.ascii());
#endif
}

void warning(const QString & message){
//  log(QString("ERROR: %1").arg(message), -1);
#if QT_VERSION >= 0x040000
    qWarning()<<message;
#else
    qWarning("%s", message.ascii());
#endif
}

void debug(const QString & message){
//  log(QString("ERROR: %1").arg(message), -1);
#if QT_VERSION >= 0x040000
    qDebug()<<message;
#else
    qDebug("%s", message.ascii());
#endif
}

int getZone(LISTREGISTER* list, int scale){
    int zone;
    double absLatMin;
    if (list->LSouthEastCoordinate != list->LSouthWestCoordinate){
      double central_meridian = (list->LSouthEastCoordinate + list->LSouthWestCoordinate)* 0.5 / M_PI * 180;
      zone = ((int)central_meridian) / 6 + 1;
      absLatMin = qMin(QABS(list->BSouthEastCoordinate), QABS(list->BSouthWestCoordinate)) / M_PI * 180;
    } else {
      double central_meridian_m = (list->YSouthEast + list->YSouthWest)* 0.5;
      zone  = (int)(central_meridian_m / 1.e6);
      absLatMin = 0;
    }

    int mult = 1;
    switch (scale) {
        case 1000000: {
            if (absLatMin <= 60 - 0.000001) {
                mult = 1;
            } else if (absLatMin <= 76 - 0.000001) {
                mult = 2;
            } else {
                mult = 4;
            }

            break;
        }
        case 500000: {
            if (absLatMin <= 60 - 0.000001) {
                mult = 1;
            } else {
                mult = 2;
            }
            break;
        }
        case 200000: {
            if (absLatMin <= 60 - 0.000001) {
                mult = 1;
            } else if (absLatMin <= 76 - 0.000001) {
                mult = 2;
            } else {
                mult = 3;
            }
            break;
        }
    }
    if (mult != 1) {
      zone = (zone - 1) / mult * mult + 1;
    }

    return zone;
}


void onError(const char* message){
//    int error = map->GetAccessError();
    int error = 0;
    if (error == 0) {
      qDebug("Error in transformToWebMercator: %s", message);
    } else {
      qDebug("Error in transformToWebMercator: %s. Error code=%d", message, error);
    }
}

double EPSILON = 1E-6;
double R = 6378137.;

int bl2PseudoMercator(double b, double l, double* x, double* y){
    if (abs(b) > (M_PI_2 - EPSILON)) {
        qDebug("latitude is too close to 90");
        return 0;
    }

    *x = R * log(tan(M_PI_4 + 0.5 * b));
    *y = R * l;
    return 1;
}

void buildMercatorMap(MAPREGISTEREX* map) {
  map->Length = sizeof(MAPREGISTEREX);
  map->MapType = MERCATOR;
  map->DataProjection = WEBMERCATOR;
  map->MaterialProjection = WEBMERCATOR;
  map->CoordinateSystem = CONDITION;
  map->EllipsoideKind = WGS_84;
  map->FirstMainParallel = 0;
  map->SecondMainParallel = 0;
  map->AxisMeridian = 0;
  map->MainPointParallel = 0;
  map->PoleLatitude = 0;
  map->PoleLongitude = 0;

  map->DeviceCapability = 200000;
  map->FlagRealPlace = 0;
  map->FrameKind = 3;
  map->HeightSystem = 255;
  map->HeightUnit = 0;
  map->OrderViewSheetFlag = 0;
  map->PlaneUnit = 0;
  map->ZoneNumber = 0;
}

HMAP transformToWebMercator(HMAP hmap, bool createNewIfExists){
    int res;

    MAPREGISTEREX mapReg;
    LISTREGISTER sheetReg;
    map->GetMapInfoEx(hmap, 1, &mapReg, &sheetReg);

    QString oldMapPath = map->GetMapPath(hmap);
    QString newMapDirPath = oldMapPath.mid(0, oldMapPath.length()-1	) + "_tr";
    QDir newMapDir(newMapDirPath);
    if (!newMapDir.exists()){
#if QT_VERSION >= 0x040000
        if (!newMapDir.mkpath(newMapDirPath)){
            throw QString("Error in transformToWebMercator: Cann't create directory %1").arg(newMapDirPath);
        }
#else
        if (!newMapDir.mkdir(newMapDirPath, true)){
            throw QString("Error in transformToWebMercator: Cann't create directory %1").arg(newMapDirPath);
        }
#endif
    }
    QString newMapPath = newMapDirPath + "/map.map";
#if QT_VERSION >= 0x040000
    QByteArray ba;
    ba.append(newMapPath);
    char newMapPath_c[strlen(ba.constData()) + 1];
    strcpy(newMapPath_c, ba.constData()) ;
#else
    char* newMapPath_c = newMapPath.ascii();
#endif
    if (QFile(newMapPath).exists(newMapPath)){
        if (createNewIfExists){

        } else {
          double newHmap = map->OpenData(newMapPath_c, GENERIC_READ);
          if (newHmap == 0){
            throw QString("Error in mapOpenData");
          }
          return newHmap;
      }
    }
#if QT_VERSION >= 0x040000
    if (DEBUG > 0) qDebug()<<"newMapPath = "<< newMapPath;
#else
    if (DEBUG > 0) qDebug("newMapPath = %s", newMapPath.ascii());
#endif
    HRSC hrsc = map->GetRscIdent(hmap, hmap);
    if (hrsc == 0){
        throw QString("Error in mapGetRscIdent");
    }
    char* rscPath = new char[513];
    if(!map->GetRscFileName(hrsc, rscPath, 512)){
        throw QString("Error in mapGetRscFileName");
    }
    if (DEBUG > 0) qDebug("rscPath = %s", rscPath);
    HMAP newHmap = 0;

    if (DEBUG > 0) qDebug("AxisMeridian=%0.8f", mapReg.AxisMeridian);

    int listCount = map->GetListCount(hmap);
    if (listCount == 0){
        throw QString("Error in mapGetListCount");
    }
    if (DEBUG > 0) qDebug("listCount=%d", listCount);
    double b;
    double l;
    double h = 0.;
    double newX;
    double newY;

    int zone = 0;
    for (int list = 1; list <= listCount; ++list){
      if (DEBUG > 0) qDebug("list=%d", list);
      if(!map->GetMapInfoEx(hmap, list, &mapReg, &sheetReg)){
          throw QString("Error in mapGetMapInfoEx");
      }
      int sourceProjection = mapReg.MaterialProjection;
      int ellipsoide = mapReg.EllipsoideKind;
      if ((zone == 0) && (sourceProjection == GAUSSCONFORMAL)) {
          zone = getZone(&sheetReg, mapReg.Scale);
          if (DEBUG > 0) qDebug("zone=%d", zone);
      }

      b = sheetReg.BNorthEastCoordinate;
      l = sheetReg.LNorthEastCoordinate;
      h = 0;
      transformCRS(b, l, h, ellipsoide, _WGS_84);
      bl2PseudoMercator(b, l, &newX, &newY);

      sheetReg.XNorthEast = newX;
      sheetReg.YNorthEast = newY;

      b = sheetReg.BSouthEastCoordinate;
      l = sheetReg.LSouthEastCoordinate;
      h = 0;
      transformCRS(b, l, h, ellipsoide, _WGS_84);
      bl2PseudoMercator(b, l, &newX, &newY);
      sheetReg.XSouthEast = newX;
      sheetReg.YSouthEast = newY;

      b = sheetReg.BNorthWestCoordinate;
      l = sheetReg.LNorthWestCoordinate;
      h = 0;
      transformCRS(b, l, h, ellipsoide, _WGS_84);
      bl2PseudoMercator(b, l, &newX, &newY);
      sheetReg.XNorthWest = newX;
      sheetReg.YNorthWest = newY;

      b = sheetReg.BSouthWestCoordinate;
      l = sheetReg.LSouthWestCoordinate;
      h = 0;
      transformCRS(b, l, h, ellipsoide, _WGS_84);
      bl2PseudoMercator(b, l, &newX, &newY);
      sheetReg.XSouthWest = newX;
      sheetReg.YSouthWest = newY;

      if (list == 1)    {
        buildMercatorMap(&mapReg);
        newHmap = map->CreateMapEx(newMapPath_c, rscPath, &mapReg, &sheetReg);
        if (newHmap == 0){
            throw QString("Error in mapCreateMapEx");
        }
      } else {
        res = map->CreateList(newHmap, &sheetReg);
        if (res == 0){
          throw QString("Error in mapCreateList");
        }
      }

      int objectCount = map->GetObjectCount(hmap, list);
      if (DEBUG > 0) qDebug("objectCount=%d", objectCount);
      int transformedObjectCount = 0;
      for (int object = 1; object<= objectCount; ++object) {     
        HOBJ hobj = map->CreateObject(hmap, list, IDFLOAT2, 0);
        if (hobj == 0){
         onError("mapCreateObject");
         continue;
        }
        HOBJ info = map->ReadObjectByNumber(hmap, hmap, hobj, list, object);
        if (info != hobj){
         onError("mapReadObjectByNumber");
         map->FreeObject(hobj);
         continue;
        }         

        int excode = map->ObjectExcode(hobj);
        int local = map->ObjectLocal(hobj);
        int kind = map->GetObjectKind(hobj);
        int key = map->ObjectKey(hobj);
        int polyCount = map->PolyCount(hobj);
        int semanticAmount = map->SemanticAmount(hobj);
        int isObject3D = map->IsObject3D(hobj);
        if (DEBUG > 1) qDebug("object=%d", object);
        if (DEBUG > 1) qDebug("kind=%d", kind);
        if (DEBUG > 1) qDebug("excode=%d", excode);
        if (DEBUG > 1) qDebug("local=%d", local);
        if (DEBUG > 1) qDebug("key=%d", key);
        if (DEBUG > 1) qDebug("polyCount=%d", polyCount);
        if (DEBUG > 1) qDebug("semanticAmount=%d", semanticAmount);
        if (excode == 0){
            onError("excode=0");
            map->FreeObject(hobj);
            continue;
        }
        if (polyCount == 0){
            onError("polyCount=0");
            map->FreeObject(hobj);
            continue;
        }

        HOBJ newHobj = map->CreateObject(newHmap, list, IDFLOAT2, 0);
        if (newHobj == 0){
          onError("mapCreateObject");
          map->FreeObject(hobj);
          continue;
        }

        res = map->SetObjectListNumber(newHobj, list);
        if (res == 0){
          onError("mapSetObjectListNumber: %d");
          map->FreeObject(hobj);
          map->FreeObject(newHobj);
          continue;
        }
        map->SetObjectKind(newHobj, kind);
        res = map->SetObjectKey(newHobj, key);
        if (res == 0){
          onError("mapSetObjectKey: %d");
          map->FreeObject(hobj);
          map->FreeObject(newHobj);
          continue;
        }

        res = map->RegisterObject(newHobj, excode, local);
        if (res == 0){
          if (map->GetRscObjectsCount(hrsc, excode, local) > 0) {
            onError("mapRegisterObject failed");
            qDebug("       list=%d", list);
            qDebug("       nom=%s", sheetReg.Nomenclature);
            qDebug("       object=%d", object);
            qDebug("       kind=%d", kind);
            qDebug("       excode=%d", excode);
            qDebug("       local=%d", local);
            qDebug("       key=%d", key);
            qDebug("       polyCount=%d", polyCount);
            map->FreeObject(hobj);
            map->FreeObject(newHobj);
            continue;
          }
        }

        for (int subject = 0; subject < polyCount; ++subject){
            if (subject != 0)  {
                if(!map->CreateSubject(newHobj)){
                    onError("mapCreateSubject: %d");
                    map->FreeObject(hobj);
                    map->FreeObject(newHobj);
                    continue;
                }
            }
        }
        int addSubject = polyCount;
        int n_subject = 0;
        for (int subject = 0; subject < polyCount; ++subject){
            int pointCount = map->PointCount(hobj, subject);
            if (DEBUG > 2) qDebug("    pointCount=%d", pointCount);
            if (pointCount == 0) {
//                onError("pointCount=0");
                ++n_subject;
                continue;
            }

//            if (map->IsObject3D(hobj)){
//              int heightType = map->GetHeightType(hobj);
//              map->SetHeightType(newHobj, heightType);
//            }

            double prev_l=0;
            int currSubject = subject;
            int n_point = 0;
            for (int number = 1; number<=pointCount; ++number) {
                double x = map->XPlane(hobj, number, subject);
                double y = map->YPlane(hobj, number, subject);
                if (DEBUG > 3) qDebug("        x=%0.8f y=%0.8f", x, y);

                double b = x;
                double l = y;
                if (sourceProjection == GAUSSCONFORMAL) {
                  gk2BL(x, y, &b, &l, zone);
                } else {
                  map->PlaneToGeo(hmap, &b, &l);
                }
                if (DEBUG > 3) qDebug("        b =%0.8f l =%0.8f", b, l);

                double h = 0.;
                if (isObject3D){
                  h = map->HPlane(hobj, number, subject);
                }
                transformCRS(b, l, h, ellipsoide, _WGS_84);

                if ((number > 1) && (QABS(l - prev_l) > M_PI)) {
                    int prevSubject;
                    int nextSubject;
                    if (currSubject == subject){
                        map->CreateSubject(newHobj);
                        currSubject = addSubject;
                        ++addSubject;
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
                    bl2PseudoMercator(b, l_PI, &newX, &newY);
                    if(!map->AppendPointPlane(newHobj, newX, newY, prevSubject)){
                        onError("mapAppendPointPlane: %d");
                        map->FreeObject(hobj);
                        map->FreeObject(newHobj);
                        break;
                    }

                    if (isObject3D){
                      map->SetHPlane(newHobj, h, number, subject);
                    }
                    bl2PseudoMercator(b, -l_PI, &newX, &newY);

                    if(!map->AppendPointPlane(newHobj, newX, newY, nextSubject)){
                        onError("mapAppendPointPlane: %d");
                        map->FreeObject(hobj);
                        map->FreeObject(newHobj);
                        break;
                    }
                    if (isObject3D){
                      map->SetHPlane(newHobj, h, number, currSubject);
                    }
                }

                bl2PseudoMercator(b, l, &newX, &newY);
                if (DEBUG > 3) qDebug("        newX=%0.8f newY=%0.8f", newX, newY);

                res = map->AppendPointPlane(newHobj, newX, newY, currSubject);
                if (res == 0){
                   onError("mapAppendPointPlane: %d");
                    qDebug("           list=%d", list);
                    qDebug("           nom=%s", sheetReg.Nomenclature);
                    qDebug("           object=%d", object);
                    qDebug("           kind=%d", kind);
                    qDebug("           excode=%d", excode);
                    qDebug("           local=%d", local);
                    qDebug("           key=%d", key);
                    qDebug("           subject=%d", subject);
                    qDebug("           currSubject=%d", currSubject);
                    qDebug("           pointCount=%d", pointCount);
                    qDebug("           number=%d", number);
                    qDebug("           x=%0.8f y=%0.8f", x, y);
                    qDebug("           b =%0.8f l =%0.8f", b, l);
                    qDebug("           newX=%0.8f newY=%0.8f", newX, newY);
                    break;
                }
                if (isObject3D){
                  map->SetHPlane(newHobj, h, number, currSubject);
                }
                prev_l = l;
                ++n_point;
            } // for (int number = 1; number<=pointCount; ++number)
            if (n_point < pointCount) {
                onError("n_point < pointCount");
                break;
            }

            if ((local == LOCAL_TITLE) || (local == LOCAL_MIXED)){
              char * text_in = new char[2048] ;
              map->GetText(hobj, text_in, 2047, subject);
              int textLength = strlen(text_in);
              if (textLength > 0){
                char * text_out = new char[textLength+1] ;
                strcpy(text_out, text_in);
                if (DEBUG > 2) qDebug("        text[%d]=%s", textLength, text_out);
                res = map->PutText(newHobj, text_out, subject);
                delete text_out;
                if (res == 0){
                    onError("mapPutText: %d");
                    qDebug("           list=%d", list);
                    qDebug("           nom=%s", sheetReg.Nomenclature);
                    qDebug("           object=%d", object);
                    qDebug("           kind=%d", kind);
                    qDebug("           excode=%d", excode);
                    qDebug("           local=%d", local);
                    qDebug("           key=%d", key);
                    qDebug("           polyCount=%d", polyCount);
                    qDebug("           textLength =%d", textLength);
                    qDebug("           textLength =%d subject =%d", textLength, subject);
                    for (int m=0; m<textLength; ++m){
                      qDebug(" %d", text_in[m]);
                    }
                    delete text_in;
                    continue;
                  } else {
                    int horizontalAlign =  map->GetTextHorizontalAlign(hobj, subject);
                    map->PutTextHorizontalAlign(newHobj, horizontalAlign, subject);
                    int verticalAlign =  map->GetTextVerticalAlign(hobj, subject);
                    map->PutTextVerticalAlign(newHobj, verticalAlign, subject);
                  }
              }
              delete text_in;
            }
            ++n_subject;
        } // for (int subject = 0; subject < polyCount; ++subject)

                if (map->ObjectBotTopUniqueness(hobj)){
                  int topScale = map->ObjectTopScale(hobj);
                  int botScale = map->ObjectBotScale(hobj);
                  if (map->SetObjectTopScale(newHobj, topScale)){
                    onError("mapSetObjectTopScale: %d");
                    qDebug("           list=%d", list);
                    qDebug("           nom=%s", sheetReg.Nomenclature);
                    qDebug("           object=%d", object);
                    qDebug("           kind=%d", kind);
                    qDebug("           excode=%d", excode);
                    qDebug("           local=%d", local);
                    qDebug("           key=%d", key);
                    qDebug("           topScale=%d", topScale);
                    qDebug("           botScale =%d", botScale);
//                    continue;
                  }
                  if (map->SetObjectBotScale(newHobj, botScale)){
                    onError("mapSetObjectBotScale: %d");
                    qDebug("           list=%d", list);
                    qDebug("           nom=%s", sheetReg.Nomenclature);
                    qDebug("           object=%d", object);
                    qDebug("           kind=%d", kind);
                    qDebug("           excode=%d", excode);
                    qDebug("           local=%d", local);
                    qDebug("           key=%d", key);
                    qDebug("           topScale=%d", topScale);
                    qDebug("           botScale =%d", botScale);
//                    continue;
                  }
                }
//                int objectScale = map->GetObjectScale(hobj);
//                if (DEBUG > 1) qDebug("objectScale=%d", objectScale);
//                if (map->SetObjectScale(newHobj, objectScale)){
//                }
//                int objectPress = map->GetObjectPress(hobj);
//                if (DEBUG > 1) qDebug("objectPress=%d", objectPress);
//                if (map->SetObjectPress(newHobj, objectPress)){
//                }
                int objectSpline = map->GetObjectSpline(hobj);
                if (map->SetObjectSpline(newHobj, objectSpline)){
                    onError("mapSetObjectSpline: %d");
//                    continue;
                }

        if (semanticAmount > 0){
          int n_sem = 0;
          for (int number = 1; number <= semanticAmount; ++number) {
                      int semanticCode = map->SemanticCode(hobj, number);
                      int semanticType = map->GetRscSemanticTypeByCode(hrsc, semanticCode);
                      char* value_in = new char[256];
                      map->SemanticValue(hobj, number, value_in, 255);
                      int valueLength = strlen(value_in);
                      if (valueLength == 0) {
//                          onError("valueLength=0");
//                          qDebug("       semanticCode=%d", semanticCode);
//                          qDebug("       semanticType=%d", semanticType);
//                          qDebug("       list=%d", list);
//                          qDebug("       nom=%s", sheetReg.Nomenclature);
//                          qDebug("       object=%d", object);
//                          qDebug("       kind=%d", kind);
//                          qDebug("       excode=%d", excode);
//                          qDebug("       local=%d", local);
//                          qDebug("       key=%d", key);
                          delete value_in;
                          continue;
                      } else {
                          char* value_out = new char[valueLength + 1];
                          strcpy(value_out, value_in);
                          if (DEBUG > 2) qDebug("    semanticCode=%d", semanticCode);
                          if (DEBUG > 2) qDebug("    semanticType=%d", semanticType);
                          if (DEBUG > 2) qDebug("    valueLength=%d", valueLength);

                          res = map->AppendSemantic(newHobj, semanticCode, value_out, valueLength);
                          delete value_out;
                          if (res == 0){
                            onError("mapAppendSemantic: %d");
                            continue;
                          }
                          delete value_in;
                      }
                      ++n_sem;
          }
//          if (n_sem < semanticAmount){
//            onError("n_sem < semanticAmount");
//            map->FreeObject(hobj);
//            map->FreeObject(newHobj);
//            continue;
//          }
        }

        int drawCount = map->DrawCount(hobj);
        if (drawCount < 0){
          int n_draw = 0;
          if (DEBUG > 1) qDebug("drawCount=%d", drawCount);
          for (int number = 1; number <= drawCount; ++number) {
            int drawImage = map->DrawImage(hobj, number);
            const char* parm = map->DrawParameters(hobj, number);
            IMGDRAW* imgDraw = (IMGDRAW*) parm;



            int drawLength = map->DrawLength(hobj, number);
            if (DEBUG > 2) qDebug("drawImage=%d", drawImage);
            if (DEBUG > 2) qDebug("drawLength=%d", drawLength);
            res = map->AppendDraw(newHobj, drawImage, parm);
            if (res == 0){
              onError("mapAppendDraw: %d");
              continue;
            }
            ++n_draw;
          }
          if (n_draw < drawCount){
              map->FreeObject(hobj);
              map->FreeObject(newHobj);
              continue;
          }
        }

        res = map->CommitObject(newHobj);
        if (res == 0){
          onError("mapCommitObject: %d");
          qDebug("       list=%d", list);
          qDebug("       nom=%s", sheetReg.Nomenclature);
          qDebug("       object=%d", object);
          qDebug("       kind=%d", kind);
          qDebug("       excode=%d", excode);
          qDebug("       local=%d", local);
          qDebug("       key=%d", key);
          qDebug("       polyCount=%d", polyCount);

          map->FreeObject(hobj);
          map->FreeObject(newHobj);
          continue;
        }
        map->FreeObject(hobj);
        map->FreeObject(newHobj);

        ++transformedObjectCount;
      } // for (int object = 1; object<= objectCount; ++object)
      if (transformedObjectCount < objectCount){
        onError("transformedObjectCount < objectCount");
      }
    } // for (int list = 1; list <= listCount; ++list)

    return newHmap;
}

int readSxfPassport(const char* c_sxfFilePath, MAPREGISTEREX* map,  LISTREGISTER* sheet){
    QFile f_sxf(c_sxfFilePath);
    if (!f_sxf.exists()){
        qDebug("File %s not found", c_sxfFilePath);
        return 0;
    }
    SxfLoader sxfLoader;
    SXFPassport sxfPassport;
    try {
        sxfLoader.readSxfPassport(f_sxf, map,  sheet, &sxfPassport);
        return 0;
    }  catch(QString message){
      error(message);
      return 0;
    }
}

HMAP loadSxf(const char* c_sxfFilePath, const char* c_mapFilePath, const char* c_rscFilePath,
             bool transformToPseudoMercator){
    QFile f_rsc(c_rscFilePath);
    if (!f_rsc.exists()){
        error(QString("File %1 not found").arg(c_rscFilePath));
        return 0;
    } else {
        info(QString(c_rscFilePath));
    }

    QFile f_sxf(c_sxfFilePath);
    if (!f_sxf.exists()){
        error(QString("File %1 not found").arg(c_sxfFilePath));
        return 0;
    } else {
        info(QString(c_sxfFilePath));
    }

    QStringList sxfFilePaths;
    QString sxfFilePath = c_sxfFilePath;
    sxfFilePaths.append(sxfFilePath);

    QString rscFilePath = c_rscFilePath;
    QString mapFilePath = c_mapFilePath;
    QString mapTitle;
    SxfLoader sxfLoader;

    MAPREGISTEREX destMap;
    memset(&destMap, 0, sizeof(MAPREGISTEREX));
    destMap.Length = sizeof(MAPREGISTEREX);

    try {
      return sxfLoader.loadSxfs(sxfFilePaths, mapFilePath, rscFilePath, mapTitle, &destMap,
                                transformToPseudoMercator);
    } catch(char* c_message){
      error(c_message);
      throw c_message;
    } catch(QString message){
#if QT_VERSION >= 0x040000
      QByteArray ba;
      ba.append(message);
      const char* c_message = ba.data();
#else
      const char* c_message = message.ascii();
#endif
      error(c_message);
      throw c_message;
    } catch(...){
      const char* c_message = "loadSxf: Unknown error in loadSxfs";
      error(c_message);
      throw c_message;
    }
}

HMAP loadDir(const char* c_dirFilePath, const char* c_mapFilePath,
             bool transformToPseudoMercator){
  QFile f_dir(c_dirFilePath);
  if (!f_dir.exists()){
        error(QString("loadDir failed: file %1 not found").arg(c_dirFilePath));
        return 0;
  }

 QFileInfo fi(c_dirFilePath);
#if QT_VERSION >= 0x040000
  QDir parentDir = fi.absoluteDir();
#else
  QDir parentDir(fi.dirPath(true));
#endif

#if QT_VERSION >= 0x040000
  if (!f_dir.open(QIODevice::ReadOnly)){
#else
  if (!f_dir.open(IO_ReadOnly)){
#endif
      throw QString("Cann't open file %1").arg(c_dirFilePath);
  }
  QTextStream ts(&f_dir);
  QString s = ts.readLine();
  if (!s.startsWith("DIR")){
      error(QString("loadDir failed: file %1 is not DIR file").arg(c_dirFilePath));
  }
  s = ts.readLine();
  QString mapTitle = "title";
  if (s.startsWith("NAME ")){
     mapTitle = s.mid(6);
     s = ts.readLine();
  }
  s = s.replace("\\","/")
       .replace("e:/common","/media/sf_common");

  QString rscFilePath;
  if (s.startsWith("/")){
    rscFilePath = s;
  } else {
#if QT_VERSION >= 0x040000
    rscFilePath = parentDir.absoluteFilePath(s);
#else
    rscFilePath = parentDir.absFilePath(s);
#endif
  }
  QFile f_rsc(rscFilePath);
  if (!f_rsc.exists()){
      error(QString("File %1 not found").arg(rscFilePath));
      return 0;
  } else {
      info(rscFilePath);
  }

  QStringList sxfFilePaths;
  while (!ts.atEnd()){
      QString s = ts.readLine();
      s = s.replace("\\","/")
           .replace("e:/common","/media/sf_common");

      QString sfxFilePath;
      if (s.startsWith("/")){
        sfxFilePath = s;
      } else {
#if QT_VERSION >= 0x040000
        sfxFilePath = parentDir.absoluteFilePath(s);
#else
        sfxFilePath = parentDir.absFilePath(s);
#endif
      }
      QFile f_sxf(sfxFilePath);
      if (!f_sxf.exists()){
          error(QString("File %1 not found").arg(sfxFilePath));
          return 0;
      }
      sxfFilePaths.append(sfxFilePath);
  }
  f_dir.close();

  QString mapFilePath = c_mapFilePath;

  MAPREGISTEREX destMap;
  memset(&destMap, 0, sizeof(MAPREGISTEREX));
  destMap.Length = sizeof(MAPREGISTEREX);

  SxfLoader sxfLoader;
  try {
    return sxfLoader.loadSxfs(sxfFilePaths, mapFilePath, rscFilePath, mapTitle, &destMap,
                              transformToPseudoMercator);
  } catch(char* c_message){
    error(c_message);
    throw c_message;
  } catch(QString message){
#if QT_VERSION >= 0x040000
    QByteArray ba;
    ba.append(message);
    const char* c_message = ba.data();
#else
    const char* c_message = message.ascii();
#endif
    error(c_message);
    throw c_message;
  } catch(...){
    const char* c_message = "loadSxf: Unknown error in loadSxfs";
    error(c_message);
    throw c_message;
  }
}

bool equalMaps(MAPREGISTEREX* m0, MAPREGISTEREX* m1){
    if (m0 == NULL) return false;
    if (m1 == NULL) return false;
    return
    (m0->MaterialProjection == m1->MaterialProjection) &&
    (m0->EllipsoideKind == m1->EllipsoideKind) &&
    (m0->ZoneNumber == m1->ZoneNumber) &&
    (m0->FirstMainParallel == m1->FirstMainParallel) &&
    (m0->SecondMainParallel == m1->SecondMainParallel) &&
    (m0->AxisMeridian == m1->AxisMeridian) &&
    (m0->MainPointParallel == m1->MainPointParallel) &&
    (m0->PoleLatitude == m1->PoleLatitude) &&
    (m0->PoleLongitude == m1->PoleLongitude);
}

void transform(double* xx, double* yy, HMAP hmap, MAPREGISTEREX* m_src, MAPREGISTEREX* m_dst,
               bool transformToPseudoMercator){
    int sourceProjection = m_src->MaterialProjection;
    int ellipsoide = m_src->EllipsoideKind;
    int zone = m_src->ZoneNumber;
    int destProjection = m_dst->MaterialProjection;
    int destEllipsoide = m_dst->EllipsoideKind;
    int destZone = m_dst->ZoneNumber;

    double x_src = *xx;
    double y_src = *yy;
    double b;
    double l;
    double h = 0;
    if (sourceProjection == GAUSSCONFORMAL) {
        gk2BL(x_src, y_src, &b, &l, zone);
    } else {
      b = x_src;
      l = y_src;
      map->PlaneToGeo(hmap, &b, &l);
    }

    if (ellipsoide != destEllipsoide) {
      transformCRS(b, l, h, ellipsoide, destEllipsoide);
    }

    double x_dst;
    double y_dst;

    if (destProjection == GAUSSCONFORMAL){
        bl2GK(b, l, &x_dst, &y_dst, destZone);
    } else
    if (transformToPseudoMercator){
        bl2PseudoMercator(b, l, &x_dst, &y_dst);
    } else {
        x_dst = b;
        y_dst = l;
        map->GeoToPlane(hmap, &x_dst, &y_dst);
     }

    *xx = x_dst;
    *yy = y_dst;
}

void transformToGeo(double xx, double yy, double& bb, double& ll, HMAP hmap, MAPREGISTEREX* m_src){
    int sourceProjection = m_src->MaterialProjection;
    int zone = m_src->ZoneNumber;

    double b;
    double l;
    if (sourceProjection == GAUSSCONFORMAL) {
        gk2BL(xx, yy, &b, &l, zone);
    } else {
      b = xx;
      l = yy;
      map->PlaneToGeo(hmap, &b, &l);
    }

//    while (l > M_PI){
//        l -= 2 * M_PI;
//    };
//    while (l < -M_PI){
//        l += 2 * M_PI;
//    };

    bb = b;
    ll = l;
}

void transformFromGeo(double& b, double& l, double& xx, double& yy, HMAP hmap, MAPREGISTEREX* m_src, MAPREGISTEREX* m_dst,
                      bool transformToPseudoMercator){
    int ellipsoide = m_src->EllipsoideKind;
    int destProjection = m_dst->MaterialProjection;
    int destEllipsoide = m_dst->EllipsoideKind;
    int destZone = m_dst->ZoneNumber;

    double h = 0;

    if (ellipsoide != destEllipsoide) {
      transformCRS(b, l, h, ellipsoide, destEllipsoide);
    }

    double x_dst;
    double y_dst;

    if (transformToPseudoMercator){
        bl2PseudoMercator(b, l, &x_dst, &y_dst);
    } else
    if (destProjection == GAUSSCONFORMAL){
        bl2GK(b, l, &x_dst, &y_dst, destZone);
    } else {
        x_dst = b;
        y_dst = l;
        map->GeoToPlane(hmap, &x_dst, &y_dst);
     }

    xx = x_dst;
    yy = y_dst;
}

void loadMap(const char* c_mapFilePath,
             bool /*transformToPseudoMercator*/){
    QFile f_map(c_mapFilePath);
    if (!f_map.exists()){
        error(QString("File %1 not found").arg(c_mapFilePath));
        return;
    } else {
        info(QString(c_mapFilePath));
    }

    QString mapFilePath = c_mapFilePath;;

    MapLoader mapLoader;
    try{
      mapLoader.loadMap(mapFilePath);
    } catch (QString message){
#if QT_VERSION >= 0x040000
      qDebug()<<message;
#else
      qDebug("%s", message.ascii());
#endif
    }

}

void clearDir(const QString &dirPath){
QDir dir(dirPath);
#if QT_VERSION >= 0x040000
    QFileInfoList entryInfoList = dir.entryInfoList();
    int j_end = entryInfoList.count();
    for (int j=0; j<j_end; ++j){
        QFileInfo fi = entryInfoList.at(j);
        QString fileName = fi.fileName();
        if (fileName == ".") continue;
        if (fileName == "..") continue;
        if (fi.isDir()){
           QString path = fi.absoluteFilePath();
           clearDir(path);
           dir.rmdir(fileName);
       } else {
           dir.remove(fileName);
       }
    }
#else
    const QFileInfoList* entryInfoList = dir.entryInfoList();
    if (entryInfoList) {
      QFileInfoListIterator it(*entryInfoList);
      QFileInfo* fi;
      while ((fi = it.current()) != 0){
        ++it;
        QString fileName = fi->fileName();
        if (fileName == ".") continue;
        if (fileName == "..") continue;
        if (fi->isDir()){
           QString path = fi->absFilePath();
           clearDir(path);
           dir.rmdir(fileName);
        } else {
           dir.remove(fileName);
        }
      }
    }
#endif
}

long int calcEPSG(MAPREGISTEREX* mapreg){
  long int epsg = mapEPSGFromRegister(mapreg);
  if (mapreg->DataProjection == 1) {
    epsg = 20000 + mapreg->ZoneNumber;
  }
  return epsg;
}
