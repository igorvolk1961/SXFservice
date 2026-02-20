#ifndef SXFLOADER_H
#define SXFLOADER_H

#include "qfile.h"
#include "qstring.h"
#include "qstringlist.h"

#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wreorder"
#include "mapapi.h"
#pragma GCC diagnostic pop
#pragma GCC diagnostic pop

#ifdef Q_OS_LINUX
#include  <iconv.h>
#else
#define iconv_t int
#endif

class SXFPassport{
public:
//    char*  filePath;
//    char*  sheetName;
    int coordinateFlag;
    int encodingFlag;
    int planeUnit;
    double frame_sw_x;
    double frame_sw_y;
    double scale;
    double deviceCapability;
    double sw_x;
    double sw_y;
    int recordCount;
public:
    SXFPassport(){};
    ~SXFPassport(){};
public:
  void recalcCoordinates(double &x, double &y);
};


class ConverterHandler{
public:
    iconv_t iconv_cd_1251;
    iconv_t iconv_cd_dos;
    iconv_t iconv_cd_utf8;
    iconv_t iconv_cd_koi8r;

public:
    ConverterHandler();
    void closeAll();
    iconv_t get(int semanticType);
};

class SxfLoader{
public:
    bool readSxfPassport(QFile &f, MAPREGISTEREX* map,  LISTREGISTER* sheet, SXFPassport* sxfPassport);
    HMAP loadSxfs(const QStringList &sxfFilePaths, const QString &mapFilePath,
                  const QString &rscFilePath, const QString &mapTitle,
                  MAPREGISTEREX* dest_map, bool transformToPseudoMercator);
private:
    void transformBorderFromGeo(LISTREGISTER* src_sheet, HMAP hmap, MAPREGISTEREX* m_src, MAPREGISTEREX* m_dst,
                            bool transformToPseudoMercator);
    void shiftBorders(LISTREGISTER * sheet, double shiftL,
                      HMAP hmap_tmp, MAPREGISTEREX* src_map, MAPREGISTEREX* dest_map,  bool transformToPseudoMercator);
    void copyBorders(LISTREGISTER * dest_sheet, LISTREGISTER * src_sheet);
    void calcBorders(int j0, const QStringList &sxfFilePaths,
                     HMAP hmap_tmp, MAPREGISTEREX* dest_map, LISTREGISTER * dest_sheet,
                     bool transformToPseudoMercator, int maxListCount, double &minY, double &maxY);
    void calcBorder(QFile &f_sxf, HMAP hmap_src, int list_src, LISTREGISTER* sheet, SXFPassport* sxfPassport);
    HMAP openTmpMap(const char* c_sxfFilePath, const char* c_mapFilePath_tmp, const char* c_rscFilePath);
    void deleteTmpMap(HMAP hmap_tmp, const QString &mapFilePath_tmp);
    void correctSheet(QFile &f, MAPREGISTEREX* map, LISTREGISTER* sheet, SXFPassport* sxfPassport,
                      HMAP hmap_tmp, HMAP hmap_src, int list_src);

    HMAP createMap(const QStringList &sxfFilePaths,
                   const QString &sxfFilePath, const QString &mapFilePath, const QString &mapFilePath_tmp,
                   const QString &rscFilePath, const QString &mapTitle,
                   MAPREGISTEREX* dest_map, LISTREGISTER* dest_sheet,
                   bool transformToPseudoMercator, HMAP &hmap_tmp,
                   ConverterHandler &converterHandler,
                   int &recordNum, int maxListPerListCount, int &listPerListCount, double &minY, double &maxY, HRSC &hrsc);
    HMAP appendToMap(bool createNewList,
                   const QString &sxfFilePath,  const QString &mapFilePath_tmp, const QString &rscFilePath,
                   HMAP hmap, int &list, int list_src,
                   MAPREGISTEREX* dest_map, LISTREGISTER* dest_sheet,
                   bool transformToPseudoMercator, HMAP hmap_tmp, ConverterHandler &converterHandler,
                   int &recordNum, int maxListPerListCount, int &listPerListCount, double minY, double maxY,
                   bool earthExtensionFlag, HRSC hrsc);
    void appendEarthExtension(bool createNewList, const QStringList &sxfFilePaths,  const QString &mapFilePath_tmp, const QString &rscFilePath,
                   HMAP hmap, int &list,
                   MAPREGISTEREX* dest_map, bool transformToPseudoMercator, HMAP hmap_tmp, ConverterHandler &converterHandler,
                   int &recordNum, int maxListCount, int &listCount, double minY, double maxY, HRSC hrsc);
    void readSxfData(HMAP hmap, int list, int list_src,
                     QFile &f_sxf, MAPREGISTEREX* map, LISTREGISTER* sheet,
                     SXFPassport* sxfPassport,
                     MAPREGISTEREX* dest_map, bool transformToPseudoMercator,
                     HMAP hmap_tmp, HMAP hmap_src, ConverterHandler &converterHandler,
                     int &recordNum, double shiftL, HRSC hrsc, bool useRecordNumberAsKey);
    void putInMap(HMAP hmap, int list,
                  char* record, MAPREGISTEREX* map, LISTREGISTER* sheet, SXFPassport* sxfPassport,
                  MAPREGISTEREX* dest_map, bool transformToPseudoMercator,
                  HMAP hmap_tmp, HMAP hmap_src, HOBJ hobj_src, ConverterHandler &converterHandler,
                  int recordNum, double shiftL, HRSC hrsc, bool equalMapsFlag, bool useRecordNumberAsKey);
#ifdef Q_OS_LINUX
    char* convertToKOI8R(char* text_out, int semanticType, int key, ConverterHandler &converterHandler);
#endif

    int readInt(QFile &fp);
    unsigned short readUShort(QFile &fp, int *pbSuccess = NULL);
    double getDouble(char* &p);
    float getFloat(char* &p);
    int getInt(char* &p);
    unsigned char getUChar(char* &p);
    unsigned short getUShort(char* &p);
    char* getText(char* &p, int textLength);
private:
    int version;
    int min_version;
};

#endif // SXFLOADER_H
