#include "sxfinfo.h"
#include "global.h"
#include "myexception.h"
#include "sxfutils.h"
#include "transform_crs.h"
#include <math.h>
#include "mapimpl.h"
#include "sxfloader/gauss_kruger.h"
#include <QFile>

SxfInfo::SxfInfo(const QString &filePath){
    this->filePath = filePath;
    this->filePath = this->filePath.replace("\\","/")
                     .replace("e:/common","/media/sf_common");
}


void SxfInfo::getRstDescription(HMAP hmap, SxfInfoRecord *r){
    QByteArray sxfPath_ba = filePath.toLocal8Bit();
    const char* sxfPath_s = sxfPath_ba.constData();
    char sxfPath_c[strlen(sxfPath_s) + 1];
    strcpy(sxfPath_c, sxfPath_s);

    MAPREGISTEREX* mapReg = r->getMapReg();
    LISTREGISTER* sheetReg = r->getSheetReg();
    if (hmap) {
        DOUBLEPOINT xy;
        map->GetRstLocation(hmap, 1, &xy);
        DFRAME frame;
        map->GetRstFrameMeters(hmap, &frame, 1);
        map->GetRstProjectionData(hmap, 1, mapReg);
        sheetReg->XNorthEast = frame.X2;
        sheetReg->YNorthEast = frame.Y2;
        sheetReg->XSouthEast = frame.X1;
        sheetReg->YSouthEast = frame.Y2;
        sheetReg->XNorthWest = frame.X2;
        sheetReg->YNorthWest = frame.Y1;
        sheetReg->XSouthWest = frame.X1;
        sheetReg->YSouthWest = frame.Y1;

        if ((mapReg->ZoneNumber == 0) || (mapReg->MaterialProjection == 0)){
            mapReg->ZoneNumber = (int)(sheetReg->YSouthWest / 1000000);
            mapReg->MaterialProjection = GAUSSCONFORMAL;
            mapReg->EllipsoideKind = 1; // Крассовского
        }
        long epsg = 20000 + mapReg->ZoneNumber;

        r->setEPSG(epsg);

            double newB;
            double newL;
            double h;
            double x;
            double y;

            x = sheetReg->XNorthEast;
            y = sheetReg->YNorthEast;
            h = 0;
            gk2BL(x, y, &newB, &newL, mapReg->ZoneNumber);
            sheetReg->BNorthEastCoordinate = newB;
            sheetReg->LNorthEastCoordinate = newL;

            x = sheetReg->XSouthEast;
            y = sheetReg->YSouthEast;
            h = 0;
            gk2BL(x, y, &newB, &newL, mapReg->ZoneNumber);
            sheetReg->BSouthEastCoordinate = newB;
            sheetReg->LSouthEastCoordinate = newL;

            x = sheetReg->XNorthWest;
            y = sheetReg->YNorthWest;
            h = 0;
            gk2BL(x, y, &newB, &newL, mapReg->ZoneNumber);
            sheetReg->BNorthWestCoordinate = newB;
            sheetReg->LNorthWestCoordinate = newL;

            x = sheetReg->XSouthWest;
            y = sheetReg->YSouthWest;
            h = 0;
            gk2BL(x, y, &newB, &newL, mapReg->ZoneNumber);
            sheetReg->BSouthWestCoordinate = newB;
            sheetReg->LSouthWestCoordinate = newL;
    }
}

void SxfInfo::getPassport(HMAP hmap, SxfInfoRecord *r, bool transformToPseudoMercator){
    if (filePath.toLower().endsWith("rsw")){
        long int rstCount = map->GetRstCount(hmap);
        if (rstCount > 0) {
            if (map->CheckExistenceRstLocation(hmap, 1)) {
               return getRstDescription(hmap, r);
            }
        }
        return;
    }
    QByteArray sxfPath_ba = filePath.toLocal8Bit();
    const char* sxfPath_s = sxfPath_ba.constData();
    char sxfPath_c[strlen(sxfPath_s) + 1];
    strcpy(sxfPath_c, sxfPath_s);

    MAPREGISTEREX* mapReg = r->getMapReg();
    LISTREGISTER* sheetReg = r->getSheetReg();
    if (hmap) {
      long int listCount = map->GetListCount(hmap);
      for (long int list = 1; list <= listCount; ++list){
          if (list == 1) {
              map->GetMapInfoEx(hmap, list, mapReg, sheetReg);
          } else {
              LISTREGISTER sr;
              map->GetMapInfoEx(hmap, list, mapReg, &sr);
              if (sheetReg->BNorthEastCoordinate < sr.BNorthEastCoordinate){
                  sheetReg->BNorthEastCoordinate = sr.BNorthEastCoordinate;
                  sheetReg->XNorthEast = sr.XNorthEast;
              }
              if (sheetReg->LNorthEastCoordinate < sr.LNorthEastCoordinate) {
                  sheetReg->LNorthEastCoordinate = sr.LNorthEastCoordinate;
                  sheetReg->YNorthEast = sr.YNorthEast;
              }
              if (sheetReg->BSouthEastCoordinate > sr.BSouthEastCoordinate){
                  sheetReg->BSouthEastCoordinate = sr.BSouthEastCoordinate;
                  sheetReg->XSouthEast = sr.XSouthEast;
              }
              if (sheetReg->LSouthEastCoordinate < sr.LSouthEastCoordinate){
                  sheetReg->LSouthEastCoordinate = sr.LSouthEastCoordinate;
                  sheetReg->YSouthEast = sr.YSouthEast;
              }
              if (sheetReg->BNorthWestCoordinate < sr.BNorthWestCoordinate){
                  sheetReg->BNorthWestCoordinate = sr.BNorthWestCoordinate;
                  sheetReg->XNorthWest = sr.XNorthWest;
              }
              if (sheetReg->LNorthWestCoordinate > sr.LNorthWestCoordinate){
                  sheetReg->LNorthWestCoordinate = sr.LNorthWestCoordinate;
                  sheetReg->YNorthWest = sr.YNorthWest;
              }
              if (sheetReg->BSouthWestCoordinate > sr.BSouthWestCoordinate){
                  sheetReg->BSouthWestCoordinate = sr.BSouthWestCoordinate;
                  sheetReg->XSouthWest = sr.XSouthWest;
              }
              if (sheetReg->LSouthWestCoordinate > sr.LSouthWestCoordinate){
                  sheetReg->LSouthWestCoordinate = sr.LSouthWestCoordinate;
                  sheetReg->YSouthWest = sr.YSouthWest;
              }
          }
      }
    } else {
      if (!map->GetSxfInfoByName(sxfPath_c, (MAPREGISTER*) mapReg, sheetReg)){
        throw MyException(qPrintable(QString("Error in mapGetSxfInfoByName  sxfPath=%1").arg(sxfPath_c)));
      }
    }
    if (transformToPseudoMercator) {
//      int sourceProjection = mapReg->MaterialProjection;
      int ellipsoide = mapReg->EllipsoideKind;

      double b;
      double l;
      double h;
      double newX;
      double newY;

      b = sheetReg->BNorthEastCoordinate;
      l = sheetReg->LNorthEastCoordinate;
      h = 0;
      transformCRS(b, l, h, ellipsoide, _WGS_84);
      bl2PseudoMercator(b, l, &newX, &newY);

      sheetReg->XNorthEast = newX;
      sheetReg->YNorthEast = newY;

      b = sheetReg->BSouthEastCoordinate;
      l = sheetReg->LSouthEastCoordinate;
      h = 0;
      transformCRS(b, l, h, ellipsoide, _WGS_84);
      bl2PseudoMercator(b, l, &newX, &newY);
      sheetReg->XSouthEast = newX;
      sheetReg->YSouthEast = newY;

      b = sheetReg->BNorthWestCoordinate;
      l = sheetReg->LNorthWestCoordinate;
      h = 0;
      transformCRS(b, l, h, ellipsoide, _WGS_84);
      bl2PseudoMercator(b, l, &newX, &newY);
      sheetReg->XNorthWest = newX;
      sheetReg->YNorthWest = newY;

      b = sheetReg->BSouthWestCoordinate;
      l = sheetReg->LSouthWestCoordinate;
      h = 0;
      transformCRS(b, l, h, ellipsoide, _WGS_84);
      bl2PseudoMercator(b, l, &newX, &newY);
      sheetReg->XSouthWest = newX;
      sheetReg->YSouthWest = newY;
    }
}


void SxfInfo::parsePassport(QByteArray &outputBody){
    QFile f(filePath);
    if (!f.exists()) {
        throw MyException(qPrintable(QString("File %1 not found").arg(filePath)));
    }
    QByteArray sxfPath_ba;
    sxfPath_ba.append(filePath);
    const char* sxfPath_s = sxfPath_ba.constData();
    char sxfPath_c[strlen(sxfPath_s) + 1];
    strcpy(sxfPath_c, sxfPath_s);
    INFOSXF infoSxf;
    if (!map->vecGetInfoSxf(sxfPath_c, &infoSxf)) {
        throw MyException(qPrintable(QString("Error in GetInfoSxf  sxfPath=%1").arg(sxfPath_c)));
    }

    size_t sheetNameLen = strlen(infoSxf.SheetName) *2 + 1;
    char sheetName[sheetNameLen];
    convertToUtf8(infoSxf.SheetName, sheetName,  sheetNameLen, 1);

    size_t nomenclatureLen = strlen(infoSxf.Nomenclature) *2 + 1;
    char nomenclature[nomenclatureLen];
    convertToUtf8(infoSxf.Nomenclature, nomenclature,  nomenclatureLen, 1);

    double toGrad  = 180. / M_PI;

    MAPREGISTER mapreg;
    LISTREGISTER sheet;
    if (!map->GetSxfInfoByName(sxfPath_c, &mapreg, &sheet)){
        throw MyException(qPrintable(QString("Error in mapGetSxfInfoByName  sxfPath=%1").arg(sxfPath_c)));
    }

    outputBody.append("{\n");
    outputBody.append(QString("  SheetName: \"%1\",\n").arg(sheetName));    // Наименование листа.
    outputBody.append(QString("  Nomenclature: \"%1\",\n").arg(infoSxf.Nomenclature)); // Номенклатура листа.
    outputBody.append(QString("  RealCoordinate: %1,\n").arg(infoSxf.RealCoordinate));   // Тип координат.
    outputBody.append(QString("  Scale: %1,\n").arg(infoSxf.Scale));            // Знаменатель базового масштаба.
    outputBody.append(QString("  RecordCount: %1,\n").arg(infoSxf.RecordCount));      // Количество записей.
    outputBody.append(QString("  MapType: %1,\n").arg(infoSxf.MapType));          // Тип электронной карты.

#ifdef GIS_OPERATOR
    outputBody.append(QString("  EPSGCode: %1,\n").arg(mapreg.EPSGCode));
#else
    outputBody.append(QString("  ProjectionFlag: %1,\n").arg(mapreg.ProjectionFlag));
#endif
    outputBody.append(QString("  EllipsoideKind: %1,\n").arg(mapreg.EllipsoideKind));
    outputBody.append(QString("  HeightSystem: %1,\n").arg(mapreg.HeightSystem));
    outputBody.append(QString("  MaterialProjection: %1,\n").arg(mapreg.MaterialProjection));
    outputBody.append(QString("  CoordinateSystem: %1,\n").arg(mapreg.CoordinateSystem));
    outputBody.append(QString("  PlaneUnit: %1,\n").arg(mapreg.PlaneUnit));
    outputBody.append(QString("  HeightUnit: %1,\n").arg(mapreg.HeightUnit));
    outputBody.append(QString("  FrameKind: %1,\n").arg(mapreg.FrameKind));
    outputBody.append(QString("  DeviceCapability: %1,\n").arg(mapreg.DeviceCapability));
    outputBody.append(QString("  DataProjection: %1,\n").arg(mapreg.DataProjection));
    outputBody.append(QString("  OrderViewSheetFlag: %1,\n").arg(mapreg.OrderViewSheetFlag));
    outputBody.append(QString("  FlagRealPlace: %1,\n").arg(mapreg.FlagRealPlace));
    outputBody.append(QString("  ZoneNumber: %1,\n").arg(mapreg.ZoneNumber));

    outputBody.append(QString("  FirstMainParallel: %1,\n").arg(mapreg.FirstMainParallel * toGrad));
    outputBody.append(QString("  SecondMainParallel: %1,\n").arg(mapreg.SecondMainParallel * toGrad));
    outputBody.append(QString("  AxisMeridian: %1,\n").arg(mapreg.AxisMeridian * toGrad, 0, 'f', 4));
    outputBody.append(QString("  MainPointParallel: %1,\n").arg(mapreg.MainPointParallel * toGrad));

    outputBody.append(QString("  XSouthWest: %1,\n").arg(sheet.XSouthWest));
    outputBody.append(QString("  YSouthWest: %1,\n").arg(sheet.YSouthWest));
    outputBody.append(QString("  XNorthWest: %1,\n").arg(sheet.XNorthWest));
    outputBody.append(QString("  YNorthWest: %1,\n").arg(sheet.YNorthWest));
    outputBody.append(QString("  XNorthEast: %1,\n").arg(sheet.XNorthEast));
    outputBody.append(QString("  YNorthEast: %1,\n").arg(sheet.YNorthEast));
    outputBody.append(QString("  XSouthEast: %1,\n").arg(sheet.XSouthEast));
    outputBody.append(QString("  YSouthEast: %1,\n").arg(sheet.YSouthEast));

    outputBody.append(QString("  BSouthWestCoordinate: %1,\n").arg(sheet.BSouthWestCoordinate * toGrad));
    outputBody.append(QString("  LSouthWestCoordinate: %1,\n").arg(sheet.LSouthWestCoordinate * toGrad));
    outputBody.append(QString("  BNorthWestCoordinate: %1,\n").arg(sheet.BNorthWestCoordinate * toGrad));
    outputBody.append(QString("  LNorthWestCoordinate: %1,\n").arg(sheet.LNorthWestCoordinate * toGrad));
    outputBody.append(QString("  BNorthEastCoordinate: %1,\n").arg(sheet.BNorthEastCoordinate * toGrad));
    outputBody.append(QString("  LNorthEastCoordinate: %1,\n").arg(sheet.LNorthEastCoordinate * toGrad));
    outputBody.append(QString("  BSouthEastCoordinate: %1,\n").arg(sheet.BSouthEastCoordinate * toGrad));
    outputBody.append(QString("  LSouthEastCoordinate: %1,\n").arg(sheet.LSouthEastCoordinate * toGrad));

    outputBody.append(QString("  MaterialKind: %1,\n").arg(sheet.MaterialKind));
    outputBody.append(QString("  MaterialType: %1,\n").arg(sheet.MaterialType));
    outputBody.append(QString("  ReliefHeight: %1,\n").arg(sheet.ReliefHeight));
    outputBody.append(QString("  Date: \"%1\",\n").arg(sheet.Date));

    outputBody.append(QString("  MagneticAngle: %1,\n").arg(sheet.MagneticAngle));
    outputBody.append(QString("  YearMagneticAngle: %1,\n").arg(sheet.YearMagneticAngle));
    outputBody.append(QString("  MeridianAngle: %1,\n").arg(sheet.MeridianAngle));
    outputBody.append(QString("  DateAngle: \"%1\"\n").arg(sheet.DateAngle));

    outputBody.append("}\n");

}
