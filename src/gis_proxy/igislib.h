#ifndef _MAPLIB_H
#define	_MAPLIB_H

extern "C" void* getMapFactory();

#ifndef IGIS_LATE_LINK

//#pragma GCC diagnostic ignored "-Wreorder"
#include "mapapi.h"
//#pragma GCC diagnostic pop

#include "rscapi.h"
#include "seekapi.h"
#include "vecexapi.h"
#include "sitapi.h"
#include "mtrexapi.h"
#else
typedef long int HMAP;
typedef long int HSITE;
typedef long int HOBJ;
typedef long int HSELECT;
typedef long int XYTYPE;
typedef long int COLORREF;
typedef char     WCHAR;

#define GENERIC_READ  0x100000

// Обработчик сообщений
typedef long int (* MSGHANDLER)
    (long int hwnd, long int code, long int p1, long int p2, long int typemsg);  // 04/04/02

#define HMESSAGE MSGHANDLER

typedef struct DOUBLEPOINT   // КООРДИНАТЫ ТОЧКИ (ПЛАВАЮЩАЯ МЕТРИКА)
{
#ifdef __cplusplus           // 11/04/01
  union { double x; double X; };
  union { double y; double Y; };

  void operator  = (double value)  {         x  = value;   y  = value;  }
   int operator != (double value)  { return (x != value || y != value); }
   int operator == (double value)  { return (x == value && y == value); }
#else
  double X;
  double Y;
#endif
}
  DOUBLEPOINT;


typedef struct DRAWPOINT     // Аналог TPoint
{
#ifdef __cplusplus
  union { XYTYPE x; XYTYPE X; };           // 13/09/00
  union { XYTYPE y; XYTYPE Y; };

  void operator  = (int value)  {         x  = value;   y  = value;  }
   int operator != (int value)  { return (x != value || y != value); }
   int operator == (int value)  { return (x == value && y == value); }

  DRAWPOINT& operator - (DRAWPOINT& draw)
    { x -= draw.x;  y -= draw.y;  return *this;}

  DRAWPOINT& operator + (DRAWPOINT& draw)
    { x += draw.x;  y += draw.y;  return *this;}
#else        // 11/04/01
  XYTYPE X;
  XYTYPE Y;
#endif
}
  DRAWPOINT;


typedef struct
{
  double X;
  double Y;
  double H;
}
  XYHDOUBLE;

typedef struct _RECT
{
    long left;
    long top;
    long right;
    long bottom;
}
    RECT;


typedef struct DFRAME        // ПЛАВАЮЩИЕ
{
  double X1;
  double Y1;
  double X2;
  double Y2;

#ifdef __cplusplus
  void operator = (double value)
  {
    X1 = value;  Y1 = value;
    X2 = value;  Y2 = value;
  }
#endif
}
  DFRAME;
typedef struct DFRAME MAPDFRAME;

typedef struct XIMAGEDESC   // Описатель битовой области XImage
{                           // (для применения с XWindow)    // 25/09/00
  char *    Point;          // Адрес начала области пикселов
  long int  Width;          // Ширина строки в пикселах
  long int  Height;         // Число строк
  long int  Depth;          // Размер элемента в битах (8,15,16,24,32)
  long int  CellSize;       // Размер элемента(пиксела) в байтах
  long int  RowSize;        // Ширина строки в байтах
}
  XIMAGEDESC;

// +++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// +++++  ФОРМУЛЯР ЛИСТА ЭЛЕКТРОННОЙ КАРТЫ  ++++++++++++++++
// +++++++++++++++++++++++++++++++++++++++++++++++++++++++++

typedef struct LISTREGISTER
{
long        Length                 ;  // Размер данной структуры

char        Nomenclature[32]       ;  // Номенклатура листа
char        ListName[32]           ;  // Название листа

char        FileName[260]          ;  // Имя файла по которому в районе будет
                                      // создан лист с данным именем
                                      // и расширениями HDR, DAT, SEM, DRW

// Прямоугольные координаты листа в метрах
double      XSouthWest             ;  // X ю-з
double      YSouthWest             ;  // Y ю-з
double      XNorthWest             ;  // X с-з
double      YNorthWest             ;  // Y с-з
double      XNorthEast             ;  // X с-в
double      YNorthEast             ;  // Y с-в
double      XSouthEast             ;  // X ю-в
double      YSouthEast             ;  // Y ю-в

// Геодезические координаты листа в радианах
double      BSouthWestCoordinate   ;  // B ю-з
double      LSouthWestCoordinate   ;  // L ю-з
double      BNorthWestCoordinate   ;  // B с-з
double      LNorthWestCoordinate   ;  // L с-з
double      BNorthEastCoordinate   ;  // B с-в
double      LNorthEastCoordinate   ;  // L с-в
double      BSouthEastCoordinate   ;  // B ю-в
double      LSouthEastCoordinate   ;  // L ю-в

long        MaterialKind           ;  // Вид исходного материала
long        MaterialType           ;  // Тип ИКМ
long        ReliefHeight           ;  // Высота сечения рельефа в дециметрах
char        Date[12]               ;  // Дата съемки "ГГГГММДД"

double      MagneticAngle          ;  // Магнитное склонение
double      YearMagneticAngle      ;  // Годовое магнитное склонение
double      MeridianAngle          ;  // Среднее сближение меридианов
char        DateAngle[12]          ;  // Дата склонения "ГГГГММДД"

long        Reserv2[3]             ;  // = 0

DOUBLEPOINT BorderSW               ;  // Служебное поле (ВСЕГДА 0 !)
}
  LISTREGISTER;

// +++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// ++++++++++++ "ФОРМУЛЯР РАЙОНА РАБОТ" ++++++++++++++++++++
// +++++++++++++++++++++++++++++++++++++++++++++++++++++++++

typedef struct MAPREGISTER
{
long        Length                 ; // Размер данной структуры

char        Name[32]               ; // Имя района
long        Scale                  ; // Знаменатель масштаба
long        ProjectionFlag         ; // Флаг соответствия проекции
long        EllipsoideKind         ; // Вид эллипсоида
long        HeightSystem           ; // Система высот
long        MaterialProjection     ; // Проекция исх. материала
long        CoordinateSystem       ; // Система координат
long        PlaneUnit              ; // Единица измерения в плане
long        HeightUnit             ; // Единица измерения по высоте
long        FrameKind              ; // Вид рамки
long        MapType                ; // Обобщенный тип карты
long        DeviceCapability       ; // Разрешающая способность прибора
long        DataProjection         ; // Наличие данных о проекции
long        OrderViewSheetFlag     ; // Порядок отображения листов
long        FlagRealPlace          ; // Признак реальных координат
long        ZoneNumber             ; // Заполняется системой при запросе
                                     // формуляра - номер зоны топокарты

                                     // В радианах
double      FirstMainParallel      ; // Первая главная параллель
double      SecondMainParallel     ; // Вторая главная параллель
double      AxisMeridian           ; // Осевой меридиан
double      MainPointParallel      ; // Параллель главной точки
}
  MAPREGISTER;

typedef struct MAPREGISTEREX
{
long        Length                 ; // Размер данной структуры

char        Name[32]               ; // Имя района
long        Scale                  ; // Знаменатель масштаба
long        ProjectionFlag         ; // Флаг соответствия проекции
long        EllipsoideKind         ; // Вид эллипсоида
long        HeightSystem           ; // Система высот
long        MaterialProjection     ; // Проекция исх. материала
long        CoordinateSystem       ; // Система координат
long        PlaneUnit              ; // Единица измерения в плане
long        HeightUnit             ; // Единица измерения по высоте
long        FrameKind              ; // Вид рамки
long        MapType                ; // Обобщенный тип карты
long        DeviceCapability       ; // Разрешающая способность прибора
                                     // Обычно равна 20 000
                                     // Для карт повышенной точности:
                                     // -1 - максимальная точность
                                     // -2 - хранить координаты в сантиметрах
                                     // -3 - хранить координаты в миллиметрах
long        DataProjection         ; // Наличие данных о проекции
long        OrderViewSheetFlag     ; // Порядок отображения листов
long        FlagRealPlace          ; // Признак реальных координат
long        ZoneNumber             ; // Заполняется системой при запросе
                                     // формуляра - номер зоны топокарты

                                     // В радианах
double      FirstMainParallel      ; // Первая главная параллель
double      SecondMainParallel     ; // Вторая главная параллель
double      AxisMeridian           ; // Осевой меридиан
double      MainPointParallel      ; // Параллель главной точки
double      PoleLatitude           ; // Широта полюса проекции
double      PoleLongitude          ; // Долгота полюса проекции
double      Reserv2[8]             ; // Резерв = 0

}
  MAPREGISTEREX;

enum SEEKTYPE        // ПОРЯДОК ПОИСКА ОБ'ЕКТОВ
{
   WO_FIRST  = 0,    // Первый в цепочке
   WO_LAST   = 2,    // Последний в цепочке
   WO_NEXT   = 4,    // Следующий за найденным ранее
   WO_BACK   = 8,    // Предыдущий от ранее найденного
   WO_CANCEL = 16,   // Включая удаленные объекты
   WO_INMAP  = 32,   // Только по одной карте (соответствующей HSELECT)
   WO_VISUAL = 64,   // Поиск только среди видимых объектов
};


enum PPLACE           // ПРИМЕНЯЕМАЯ СИСТЕМА КООРДИНАТ
{
   PP_MAP     = 1,    // КООРДИНАТЫ ТОЧЕК В СИСТЕМЕ КАРТЫ В ДИСКРЕТАХ
   PP_PICTURE = 2,    // КООРДИНАТЫ ТОЧЕК В СИСТЕМЕ ИЗОБРАЖЕНИЯ В ПИКСЕЛАХ
   PP_PLANE   = 3,    // КООРДИНАТЫ ТОЧЕК В ПЛОСКОЙ ПРЯМОУГОЛЬНОЙ СИСТЕМЕ
                      // НА МЕСТНОСТИ В МЕТРАХ
   PP_GEO     = 4,    // КООРДИНАТЫ ТОЧЕК В ГЕОДЕЗИЧЕСКИХ КООРДИНАТАХ
                      // В РАДИАНАХ
};

enum KIND                 // ВИДЫ ФОРМАТОВ МЕТРИКИ
{
  IDSHORT2  = 0x7FFF7FFF, // двухбайтовая целочисленная
  IDLONG2   = 0x7FFE7FFE, // четырехбайтовая целочисленная
  IDFLOAT2  = 0x7FFD7FFD, // с плавающей запятой
  IDDOUBLE2 = 0x7FFC7FFC, // с плавающей запятой двойной точностью
  IDSHORT3  = 0x7FFB7FFB, // двухбайтовая целочисленная трехмерная
  IDLONG3   = 0x7FFA7FFA, // четырехбайтовая целочисленная трехмерная
  IDFLOAT3  = 0x7FF97FF9, // с плавающей запятой трехмерная
  IDDOUBLE3 = 0x7FF87FF8, // с плавающей запятой двойной точностью трехмерная
  IDBAD     = 0x7FF87FF7  // неизвестный вид
};

typedef enum how       // КОДЫ УСЛОВИЙ ПОИСКА ПО СЕМАНТИКЕ
{
    CMBAD      = 0,    // ОШИБКА В ДАННЫХ
    CMPASS     = 0,    // ОТСУТСТВИЕ КОДА СЕМАНТИКИ  //11/12/03
      LESS     = 1,    // МЕНЬШЕ
    CMLESS     = 1,    // МЕНЬШЕ
    CMLESSEQ   = 3,    // МЕНЬШЕ ИЛИ РАВНО
      EQUAL    = 2,    // РАВНО
    CMEQUAL    = 2,    // РАВНО
    CMNOTEQ    = 5,    // НЕ РАВНО
      MORE     = 4,    // БОЛЬШЕ
    CMMORE     = 4,    // БОЛЬШЕ
    CMMOREEQ   = 6,    // БОЛЬШЕ ИЛИ РАВНО
    CMANY      = 7,    // ЛЮБОЕ ЗНАЧЕНИЕ

    // КОДЫ ОБОБЩАЮЩИХ УСЛОВИЙ
    CMOR       = 16,   // "ИЛИ" - ХОТЯ БЫ ОДНО ВЫПОЛНЯЕТСЯ
    CMAND      = 32,   // "И"   - ВСЕ ДОЛЖНЫ ВЫПОЛНИТЬСЯ
}
    HOW;

typedef struct INFOSXF {
  char  SheetName[32];
  char  Nomenclature[32];
  long  RealCoordinate;
  long  Scale;
  long  RecordCount;
  long  MapType;
                  } INFOSXF;

#endif

#include "qstring.h"

class IMap{
public:
    virtual QString init() = 0;
    virtual bool useGisLibrary() = 0;


   // Открыть векторные данные (аналогично mapOpenData)
  // Возвращает идентификатор открытой векторной карты (TMapAccess*)
  // mapname - имя файла MAP,
  // mode - режим чтения/записи (GENERIC_READ, GENERIC_WRITE или 0)
  // GENERIC_READ - все данные только на чтение, при этом не открываются
  // файлы \Log\name.log и \Log\name.tac - протокол работы и журнал транзакций
  // При ошибке возвращает ноль
  virtual HMAP OpenData(const char * mapname,
                                long int mode = 0) = 0;

  // Закрыть все данные электронной карты
  // hmap -  идентификатор открытых данных
  // Идентификатор HMAP становится недействительным !
 virtual void CloseMap(HMAP hMap) = 0;

    /*
        Закрыть все данные электронной карты.
        \param hMap Идентификатор открытых данных;
        Идентификатор HMAP становится недействительным!
    */
    virtual void CloseData(HMAP hMap) = 0;

  // Создать новый район (новую векторную карту)
  // mapname - полное имя файла карты
  // rscname - полное имя файла ресурсов
  // Возвращает идентификатор открытой векторной карты (TMapAccess*)
  // Структуры MAPREGISTER и LISTREGISTER описаны в mapcreat.h
  // При ошибке возвращает ноль
 virtual HMAP CreateMapEx(const char * mapname,
                                    const char * rscname,
                                    MAPREGISTEREX * mapreg,
                                    LISTREGISTER * listreg) = 0;

  // Закрыть и Удалить векторную карту (все файлы данных)
  // hmap - идентификатор открытых данных
  // После удаления идентификатор hMap не должен использоваться,
  // как после mapCloseData()
  // При ошибке возвращает ноль
  virtual long int DeleteMap(HMAP hMap) = 0;

  // Удаление района работ            // 09/01/07
  // name - имя района
  // Классификатор необходимо удалить отдельно
  // При ошибке возвращает ноль
  virtual long int DeleteMapByName(const char * name) = 0;

  // Установить путь к общим файлам классификаторам (RSC)
  // При ошибке возвращает ноль
  virtual const char * SetCommonRscPath(const char * rscpath) = 0;

// Вывести изображение карты в XImage (массив)
 // Данная функция реализована для XWindow !
 // Описание структуры XIMAGEDESC в maptype.h
 // hmap - идентификатор открытых данных
 // x,y - координаты левого верхнего угла внутри
 // битовой области XImage для размещения изображения
 // rect - выводимый фрагмент карты
 // При ошибке в параметрах возвращает ноль
    virtual long int PaintToXImage(HMAP hmap,
                                     XIMAGEDESC * imagedesc,
                                     long int x, long int y,
                                     RECT * rect) = 0;

  // Запросить/Установить цвет фона отображаемой карты
  // hmap - идентификатор открытых данных
  // color - цвет фона
  // При изменении цвета фона необходимо перерисовать весь экран
  // При ошибке возвращает 0x0FFFFFF (белый)
   virtual COLORREF GetBackColor(HMAP hmap) = 0;

  // Закрыть пользовательскую карту в заданном районе работ
  // hMap - идентификатор открытой карты
  // hSite - идентификатор открытой пользовательской карты
  // Если hSite == 0, закрываются все данные обстановки
  // При ошибке возвращает ноль
  virtual long int CloseSiteForMap(HMAP hMap,
                                            HSITE hSite) = 0;

  // Открыть пользовательскую карту в заданном районе работ
  // (добавить в цепочку пользовательских карт (в обстановку))
  // Возвращает идентификатор открытой пользовательской карты
  // hMap     - идентификатор открытой карты
  // sitename - имя открываемого файла пользовательской карты
  // mode     - режим чтения/записи (GENERIC_READ, GENERIC_WRITE
  //            или 0) GENERIC_READ - все данные только на чтение
  // При ошибке возвращает ноль
  virtual HSITE OpenSiteForMap(HMAP hMap,
                                          const char * sitename,
                                          long int mode) = 0;

 // Преобразование из геодезических координат в радианах
 // в метры на местности в соответствии с проекцией карты
 // (поддерживается не для всех карт !)
 // hmap - идентификатор открытых данных
 // Bx,Ly  - преобразуемые координаты
 // на входе радианы, на выходе - метры
 // При ошибке возвращает 0
 virtual long int GeoToPlane(HMAP hmap,double *Bx, double *Ly) = 0;

 // Преобразование из метров на местности в геодезические
 // координаты в радианах в соответствии с проекцией карты
 // (поддерживаетс не для всех карт !)
 // Применение :
 // if (mapIsGeoSupported())   |  или :
 //   {                        |  if (mapIsGeoSupported())
 //     B = Xmet; L = Ymet;    |    {
 //     mapPlan2Geo(B,L);      |      mapPlan2Geo(B=Xmet,L=Ymet);
 //   }                        |    }
 // hmap - идентификатор открытых данных
 // Bx,Ly  - преобразуемые координаты
 // на входе метры, на выходе - радианы
 // При ошибке возвращает 0
 virtual long int PlaneToGeo(HMAP hmap,double *Bx, double *Ly) = 0;

 // Преобразование из метров на местности в пикселы на
 // изображении
 // hmap - идентификатор открытых данных
 // x,y  - преобразуемые координаты
 virtual void PlaneToPicture(HMAP hmap,double * x, double * y) = 0;

  // Загрузить карту из файла SXF
virtual long int vecLoadSxfToMap(char * namesxf,
                                     char * namemap,
                                     char * namersc,
                                     HMESSAGE handle) = 0;

// Выгрузка из внутреннего формата в формат SXF(Windows)
// ----------------------------------------------------------------
 virtual long int vecSaveSxfFromMap(char * namemap,
                                       int list,
                                       char * namesxf,
                                       HMESSAGE handle) = 0;


// Загрузить карту по списку DIR
  virtual long int vecLoadDirToMap(char* namedir,
                                     char* namemap,
                                     HMESSAGE handle) = 0;

//  Получение справочной информации о листе из SXF
  virtual  long int vecGetInfoSxf(char * namesxf,
                                  INFOSXF * infosxf) = 0;

// Запросить паспортные данные векторной карты
// по имени файла SXF
// Структуры MAPREGISTER и LISTREGISTER описаны в mapcreat.h
// При ошибке возвращает ноль
  virtual long int GetSxfInfoByName(const char * name,
                                     MAPREGISTER * map,
                                     LISTREGISTER * sheet) = 0;

  // Запросить количество открытых пользовательских карт
  // hMap - идентификатор открытой карты
  // При ошибке возвращает ноль
  virtual long int GetSiteCount(HMAP hMap) = 0;

  // Запросить название карты
  // hMap   - идентификатор открытой основной карты
  // При ошибке возвращает пустую строку
  virtual const char * GetMainName(HMAP hMap) = 0;

  // Запросить название карты
  // hMap   - идентификатор открытой основной карты
  // hSite  - идентификатор открытой пользовательской карты
  // При ошибке возвращает пустую строку
  virtual const char * GetSiteName(HMAP hMap,HSITE hSite) = 0;

  // Определить идентификатор открытой пользовательской карты
  // по ее номеру в цепочке
  // hMap   - идентификатор открытой карты
  // number - номер пользовательской карты в цепочке
  // Если number == 0, возвращается идентификатор фоновой
  // (базовой) карты, равный hMap (он может применяться вместо HSITE)!
  // При ошибке возвращает ноль
  virtual HSITE GetSiteIdent(HMAP hMap,long int number) = 0;

 // Вычисление значения абсолютной высоты (point->H) в заданной
 // точке (point->X,point->Y) по данным векторной карты.
 // Координаты точки задаются в метрах в системе координат
 // векторной карты.
 // В случае ошибки при вычислении высоты возвращает 0.
 virtual long int CalcAbsoluteHeight(HMAP hMap,XYHDOUBLE* point) = 0;

  // Создать контекст (описание условий) поиска/отображения
  // объектов карты
  // В состав условий отбора объектов входят : слой,
  // локализация, диапазон номеров объектов, характеристики
  // (семантика) объекта, область расположения (метрика) объекта
  // В созданном контексте доступны все объекты карты без исключений
  // Запрашивается минимум 10 Кб памти,
  // если заданы условия поиска по метрике и семантике - до 300 Кб
  // Каждый созданный контекст должен быть удален, когда
  // он больше не используется
  // hMap   - идентификатор открытой основной карты
  // hSite  - идентификатор открытой пользовательской карты
  // Параметры hMap,hSite необходимы,
  // когда устанавливаются условия поиска/отображения по семантике,
  // иначе - можно применять mapCreateMapSelectContext()
  // При ошибке возвращает ноль
  virtual HSELECT CreateSiteSelectContext(HMAP hmap,HSITE hSite) = 0;

  // Удалить контекст (описание условий) поиска/отображения
  // объектов карты
  // select - контекст (описание условий) поиска/отображения.
  virtual void DeleteSelectContext(HSELECT select) = 0;

  // Установить доступ ко всем видам данных
  // контекста поиска/отображения
  // select - контекст (описание условий) поиска/отображения.
  // При ошибке возвращает ноль
  virtual long int ClearSelectContext(HSELECT select) = 0;

  // Cоздать пустой объект пользовательской карты (обстановки)
  // (создание подобъекта - см. редактирование метрики объекта)
  // По умолчанию метрика 2-ух мерная
  // hMap  - идентификатор открытой основной карты
  // hSite - идентификатор открытой пользовательской карты
  //         в которой будет расположен создаваемый объект
  // text  - признак метрики с текстом (объекты типа "подпись")
  // kind  - формат метрики
  // После вызова функций типа What...() и Seek...() все параметры
  // полученного объекта могут измениться (text,kind и т.п.)
  // Для каждого полученного и больше не используемого
  // идентификатора HOBJ необходим вызов функции FreeObject()
  // При ошибке возвращает ноль
  virtual HOBJ CreateSiteObject(HMAP hMap,HSITE hSite,
                                   long int kind = IDDOUBLE2,
                                   long int text = 0) = 0;

  // Удалить описание объекта векторной карты из памяти
  // info - идентификатор объекта карты в памяти
  // Для сохранения объекта на карте необходимо
  // до вызова mapFreeObject(...) выполнить функцию
  // mapCommitObject(...)
  // При ошибке возвращает ноль
  virtual void FreeObject(HOBJ info) = 0;

 // ЗАПРОС ОБ'ЕКТА ПО ЗАДАННЫМ КООРДИНАТАМ
 // hMap - идентификатор открытой карты.
 // info - идентификатор объекта в памяти,
 //        предварительно созданного функцией mapCreateObject()
 //        или mapCreateSiteObject(),
 //        в котором будет размещен результат поиска.
 // Поиск выполнется среди тех объектов,которые
 // соответствуют условиям HSELECT !
 // select- контекст условий выбора объектов,
 // place - система координат,
 // frame - прямоугольная область поиска объекта в системе координат,
 //         заданной переменной place (PP_PLANE,PP_GEO, ...)
 // flag  - порядок поиска объектов (WO_FIRST, WO_NEXT...)
 // Выбор объекта в "точке" лучше начинать с последнего, то
 // есть того, что нарисован поверх остальных (это чуть медленнее
 // прямого поиска).
 // При поиске с флажками WO_NEXT,WO_BACK параметр info должен
 // содержать результат предыдущего поиска.
 // Если объект не найден - возвращает ноль,
 // иначе - возвращает значение info !

 virtual HOBJ WhatObjectBySelect(HMAP hMap,HOBJ info,
                                    MAPDFRAME * frame,
                                    HSELECT select,
                                    long int flag = WO_LAST,
                                    long int place = PP_MAP) = 0;

 // Запросить последовательный номер кода семантической
 // характеристики объекта (c 1)                                   // 20/07/06
 // info    - идентификатор объекта карты в памяти
 // code    - код семантической характеристики в классификаторе
 // При ошибке возвращает ноль
 virtual long int SemanticNumber(HOBJ info,long int code) = 0;

 // Запросить значение семантической характеристики объекта
 // в символьном раскодированном виде с добавлением единицы
 // измерения в символьном виде
 // Например: Для семантики "СОСТОЯНИЕ" значение "5"
 // заменется на "жилой";
 // Дл семантики "ВЫСОТА" значение "205,5" заменется
 // на "205,5 м"
 // info    - идентификатор объекта карты в памяти
 // number  - последовательный номер характеристики (c 1),
 // place   - адрес размещения строки,
 // maxsize - максимальная длина строки
 // При ошибке возвращает ноль
 virtual long int SemanticValueFullName(HOBJ info,long int number,
                                                  char * place,long int maxsize) = 0;

  // Запросить состав отображаемых объектов пользовательской карты
  // (для фоновой : hSite = hMap)
  // hMap   - идентификатор открытой основной карты
  // hSite  - идентификатор открытой пользовательской карты
  // select - идентификатор контекста поиска/отображения
  // в который будут помещены текущие условия отображения
  // см. mapCreateMapSelectContext(...)
  // При ошибке возвращает ноль
 virtual long int GetSiteViewSelect(HMAP hmap,HSITE hSite,
                                              HSELECT select) = 0;

  // Установить состав отображаемых объектов
  // hMap   - идентификатор открытой основной карты
  // hSite  - идентификатор открытой пользовательской карты
  // select - идентификатор контекста поиска/отображения
 virtual void SetSiteViewSelect(HMAP hmap,HSITE hSite,
                                          HSELECT select) = 0;

  // Запросить число слоев на карте
  // hMap   - идентификатор открытой основной карты
  // hSite  - идентификатор открытой пользовательской карты
  // При ошибке возвращает ноль
  virtual long int GetSiteLayerCount(HMAP hMap,HSITE hSite) = 0;

  // Запросить название слоя по его номеру
  // hMap   - идентификатор открытой основной карты
  // hSite  - идентификатор открытой пользовательской карты
  // number - номер слоя
  // Номер первого слоя 0
  // При ошибке возвращает пустую строку
 virtual const char * GetSiteLayerName(HMAP hMap,HSITE hSite,
                                                 long int number) = 0;

  // Установить доступ к объектам с заданным номером
  // слоя (сегмента)
  // select - контекст условий поиска
  // layer  - номер слоя(сегмента), начинается с 0 (!),
  // если равен -1 (0xFFFFFFFF), то устанавливается
  // доступ ко всем слоям сразу;
  // check  - доступность слоя (0 - нет доступа, != 0 - есть)
  // Термин Layer явлется синонимом слова Segment
  virtual void SelectLayer(HSELECT select, long int layer,
                              long int check) = 0;

  // Добавить условие в список
  // select - контекст условий поиска
  // code   - коды условий (1-LESS,3-MORE, ... - см. MAPTYPE.H)
  // value  - значение для условия
  // При ошибке возвращает ноль, иначе - номер условия
  virtual long int SelectSemanticAppend(HSELECT select,long int code,
                                           long int semcode,
                                           const char * value) = 0;

  // Поиск объектов по заданным условиям среди всех объектов
  // hMap   - идентификатор открытой основной карты
  // hSite  - идентификатор открытой пользовательской карты
  // info     - идентификатор существующего объекта,
  // созданного функцией mapCreateObject() или mapCreateSiteObject(),
  // в котором будет размещен результат поиска,
  // select - условия поиска объекта,
  // flag - порядок поиска объектов (WO_FIRST, WO_NEXT...)
  // Если объект не найден - возвращает ноль
  virtual HOBJ SeekSiteSelectObject(HMAP hMap,HSITE hSite,
                                             HOBJ info,HSELECT select,
                                             long int flag) = 0;

  // Установить масштаб отображения (знаменатель масштаба)
  //  Параметры:
  //          hmap - идентификатор открытых данных
  //          x, y - координаты предполагаемого "центра изображения"
  //                 (любой точки привязки) в окне в текущем масштабе
  //         scale - реальный масштаб отображения, который желают получить
  //  Возвращает:   0 - масштаб не изменился,  1 - масштаб изменился
  //          x, y - координаты предполагаемого "центра изображения"
  //                 в окне относительно всей картинки
  //                 в новом масштабе отображения
 virtual long int SetViewScale(HMAP hmap,long int * x,
                                         long int * y,
                                         float scale) = 0;

 // Запросить замкнутость объекта/подобъекта
 // info   - идентификатор объекта карты в памяти
 // number - номер подобъекта (для объекта - равен нулю)
 // Возвращает:  0 - не замкнут, не 0 - замкнут
  virtual long int GetExclusiveSubject(HOBJ info, long int number) = 0;

  // Разрешить/Запретить выдачу сообщений на экран
  // (серверный режим работы)
  // enable = 0  - запрет выдачи сообщений,
  // Возвращает предыдущее значение флага
  virtual long int MessageEnable(long int enable) = 0;

 // Запрос числа точек метрики объекта/подобъекта
 // info    - идентификатор объекта карты в памяти
 // subject - номер подобъекта (если = 0, обрабатывается объект)
 // При ошибке возвращает ноль
  virtual long int PointCount(HOBJ info,long int subject) = 0;

 // Запрос числа составных частей (подобъектов + 1)
 // info    - идентификатор объекта карты в памяти
 // Если подобъектов нет - возвращает 1 (только объект)
 // При ошибке возвращает ноль
 virtual long int PolyCount(HOBJ info) = 0;

 // Запрос координаты точки объекта в прямоугольной системе
 // в метрах на местности
 // info    - идентификатор объекта карты в памяти
 // number - номер точки (начинается с 1)
 // subject - номер подобъекта (если = 0, обрабатывается объект)
 // При ошибке возвращает ноль
 virtual double XPlane(HOBJ info,
                                    long int number  = 1,
                                    long int subject = 0) = 0;
 virtual double YPlane(HOBJ info,
                                 long int number  = 1,
                                 long int subject = 0) = 0;

 // Запросить число семантических характеристик у объекта
 // info  - идентификатор объекта карты в памяти
 // При ошибке возвращает ноль
 virtual long int SemanticAmount(HOBJ info) = 0;

 // Запросить код семантической характеристики объекта
 // info    - идентификатор объекта карты в памяти
 // number  - последовательный номер характеристики (c 1)
 // При ошибке возвращает ноль
 virtual long int SemanticCode(HOBJ info,long int number) = 0;

  // Заполнение справочных данных в зависимости от типа карты           // 22/12/05
  // Струтктуры MAPREGISTEREX, LISTREGISTER описаны в mapcreate.h
  // При ошибке возвращает ноль
  virtual long int RegisterFromMapType(int maptype, MAPREGISTEREX * mapreg) = 0;

  // Запросить код ошибки последней операции доступа к данным
  // Коды ошибок - см. maperr.rh
  virtual long int GetAccessError() = 0;

  // Запросить прямоугольные координаты габаритов карты
  // в метрах (система координат PLANE)
  // X - снизу вверх, Y - слева направо
  // т.1 - нижний левый угол,
  // т.2 - верхний правый
  // hmap - идентификатор открытых данных
  virtual double GetMapX1(HMAP hmap) = 0;
  virtual double GetMapY1(HMAP hmap) = 0;
  virtual double GetMapX2(HMAP hmap) = 0;
  virtual double GetMapY2(HMAP hmap) = 0;

  // Запросить паспортные данные векторной карты
  // Структуры MAPREGISTER и LISTREGISTER описаны в mapcreat.h
  // hmap - идентификатор открытых данных
  // sheetnumber - номер листа карты для
  // которого запрашиваются паспортные данные
  // При ошибке возвращает ноль
  virtual long int GetMapInfoEx(HMAP hmap,long int sheetnumber,
                                 MAPREGISTEREX * map,
                                 LISTREGISTER * sheet) = 0;

  // Запросить точный масштаб отображения карты
  // hmap - идентификатор открытых данных
  // Возвращает значение знаменателя масштаба
  virtual double GetRealShowScale(HMAP hmap) = 0;
  
 // Запросить ширину пиксела изображения карты в метрах на местности
 // для текущего масштаба изображения                  // 22/11/06
 // При ошибке возвращает ноль
  virtual double GetPixelWidth(HMAP hMap) = 0;

 // Запросить высоту пиксела изображения карты в метрах на местности
 // для текущего масштаба изображения
 // При ошибке возвращает ноль
  virtual double GetPixelHeight(HMAP hMap) = 0;

/*************************************************************************/

    /*
        Запросить путь к паспорту карты.
        \param hMap Идентификатор открытых данных;
        \returns
        При ошибке возвращает пустую строку.
    */
    virtual const char * GetMapPath(HMAP hMap) = 0;

    /*
        Запросить идентификатор классификатора карты.
        \param hMap Идентификатор открытой карты;
        \param hSite Идентификатор открытой пользовательской карты;
        \returns
        При ошибке возвращает ноль.
    */
    virtual  HRSC GetRscIdent(HMAP hMap,HSITE hSite) = 0;

    /*
        Запросить имя файла классификатора.
        \param hRsc Идентификатор классификатора карты;
        \param target Строка для размещения полного имени файла;
        \param size Размер строки;
        \returns
        При ошибке возвращает ноль.
    */
    virtual  long int GetRscFileName(HRSC hRsc,
                                         char * target, long int size) = 0;

    /*
        Запросить общее число листов в районе.
        \param hMap Идентификатор открытых данных;
        \returns
        При ошибке возвращает ноль.
    */
    virtual long int GetListCount(HMAP hMap) = 0;

    /*
        Запросить число открытых файлов матричных данных.
        \param hMap Идентификатор открытой карты;
        \returns
        При ошибке возвращает ноль.
    */
    virtual long int GetMtrCount(HMAP hMap) = 0;

    /*
        Запросить число открытых файлов растровых данных.
        \param hMap Идентификатор открытой карты;
        \returns
        При ошибке возвращает ноль.
    */
    virtual long int GetRstCount(HMAP hMap) = 0;

    /*
    Запросить данные о проекции растра.
    \param hMap        Идентификатор открытой векторной карты;
    \param number      Номер файла в цепочке;
    \param mapregister Адрес структуры, в которой будут размещены
                       данные о проекции;
    \returns
    При ошибке возвращает ноль.
*/
    virtual long int GetRstProjectionData(HMAP hMap, int number,
                                                 MAPREGISTEREX * mapregister) = 0;


    /*
        Запросить габариты растра в метрах в районе работ.
        \param hMap   Идентификатор открытой векторной карты;
        \param number Номер файла в цепочке;
        \param frame  Возвращаемые габариты растра;
        \returns
        При ошибке возвращает ноль.
    */
    virtual long int GetRstFrameMeters(HMAP hMap, DFRAME *frame,
                                                  long int number) = 0;


    /*
        Запросить привязку растра в районе работ(в метрах).
        \param hMap     Идентификатор открытой векторной карты;
        \param number   Номер файла в цепочке;
        \param location Координаты юго-западного угла растра(в метрах);
        \returns
        При ошибке возвращает ноль.
    */
    virtual long int GetRstLocation(HMAP hMap, long int number,
                                               DOUBLEPOINT * location) = 0;

    /*
        Запросить флаг существования привязки растра.
        \param hMap   Идентификатор открытой векторной карты;
        \param number Номер файла в цепочке;
        \returns
        При ошибке возвращает ноль.
    */
    virtual long int CheckExistenceRstLocation(HMAP hMap,long int number) = 0;

    /*
        Cоздать пустой объект векторной карты.
        \details
        (создание подобъекта - см. редактирование метрики).\n
        По умолчанию метрика FLOAT - 2-ух мерная.
        \param hMap Идентификатор открытых данных;
        \param sheetnumber Номер листа в котором будет расположен;
               создаваемый объект;
        \param kind Тип создаваемой метрики (описан в maptype.h);
        \param text Признак метрики с текстом (объекты типа "подпись");
                    (устанавливается автоматически при вызове mapPutText(...)).
        После вызова функций типа What...() и Seek...() все параметры
        полученного объекта могут измениться (text, kind, list и т.п.).
        \returns
        При ошибке возвращает ноль.
    */
    virtual HOBJ CreateObject(HMAP hMap,long int sheetnumber = 1,
                                         long int kind = IDFLOAT2,
                                         long int text = 0) = 0;

    /* seekapi.h
        Выбор объекта по номеру листа и последовательному номеру объекта
        (прямой доступ к объекту без перебора).
        \param hMap   Идентификатор открытой карты;
        \param hSite  Идентификатор открытой пользовательской карты;
        \param info   Идентификатор существующего объекта,
                      в котором будет размещен результат поиска;
        \param list   Номер листа (для пользовательской карты всегда 1);
        \param object Последовательный номер объекта в листе
                      (начиная с 1 до mapGetObjectCount(...)
                      или mapGetSiteObjectCount(...));
        \returns
        Если объект имеет признак "удален" - возвращает 1!
        При успешном выполнении возвращает значение info.
        При ошибке возвращает ноль.
    */
    virtual HOBJ ReadObjectByNumber(HMAP hMap, HSITE hSite, HOBJ info,
                                               long int list, long int object) = 0;

    /*
        Запросить классификационный код объекта.
        \param info Идентификатор объекта карты в памяти;
        \returns
        При ошибке возвращает ноль (ноль допустим для нового объекта).
    */
    virtual long int ObjectExcode(HOBJ info) = 0;

    /*
        Запросить характер локализации объекта.
        \param info Идентификатор объекта карты в памяти;
        \returns
        При ошибке возвращает ноль (ноль допустим).
    */
    virtual long int ObjectLocal(HOBJ info) = 0;

    /*
        Запросить формат хранения метрики (IDSHORT2, ..., IDDOUBLE3).
        \param info Идентификатор объекта карты в памяти;
        \returns
        При ошибке возвращает ноль, иначе - тип формата хранения метрики.
    */
    virtual long int GetObjectKind(HOBJ info) = 0;

    /*
        Установить тип и размерность метрики объекта.
        \param info Идентификатор объекта карты в памяти;
        \param kind Тип метрики (см. maptype.h);
                    (например : IDFLOAT2, IDDOUBLE3, и т.п.,
                    объекты пользовательской карты и рамка листа
                    всегда имеют тип DOUBLE);
        Пересчет выполняется с сохранением существующих координат.
        \returns
        При ошибке возвращает ноль.
    */

    virtual long int SetObjectKind(HOBJ info, long int kind) = 0;

    /*
        Запросить уникальный номер объекта.
        \param info Идентификатор объекта карты в памяти;
        \returns
        При ошибке возвращает ноль (ноль допустим).
    */
    virtual long int ObjectKey(HOBJ info) = 0;

    /*
       Установить уникальный номер объекта.
        \param info   Идентификатор объекта карты в памяти;
        \param number Уникальный номер объекта в листе;
        \warning
        Программа, вызывающая данную функцию, должна обеспечить уникальность
        номеров в листе!;
        \returns
        При ошибке возвращает ноль (ноль допустим).
    */
    virtual long int SetObjectKey(HOBJ info, long int number) = 0;

    /*
        Запрос, имеет ли объект 3-мерную метрику.
        \param info Идентификатор объекта карты в памяти;
        \returns
        Если да, возвращает ненулевое значение.
    */
    virtual long int IsObject3D(HOBJ info) = 0;

    /*
        Установить номер листа для нового объекта.
        \param info Идентификатор объекта карты в памяти;
        \param list Последовательный номер листа (начиная с 1);
        Обнуляет последовательный и уникальный номера объекта.
        \returns
        При ошибке возвращает ноль.
    */
    virtual long int SetObjectListNumber(HOBJ info, long int list) = 0;

    /*
        Удалить подобъект в записи метрики.
        \param info   Идентификатор объекта карты в памяти;
        \param number Номер удаляемого подобъекта (начиная с 0);
                      \warning Если равен (-1), то удаляется вся метрика объекта!

        Текущей становится первая точка объекта
        \returns
        При ошибке возвращает ноль.
    */
    virtual long int DeleteSubject(HOBJ info, long int number) = 0;


    /*
       Сформировать описание нового(!) объекта по внешнему коду и локализации.
        \param info   Идентификатор объекта карты в памяти;
        \param excode Внешний код объекта (числовой);
        \param local  Локализация (LOCAL_LINE, LOCAL_POINT, ...);
        Вызывается после mapCreateObject(...) и добавления семантики
        (если она еCreateMapExсть).
        \returns
        При ошибке возвращает ноль.
    */
    virtual long int RegisterObject(HOBJ info, long int excode,
                                               long int local) = 0;

    /*
        Сформировать описание нового графического объекта
        по номеру слоя (из классификатора карты) и локализации.
        \param info  Идентификатор объекта карты в памяти;
        \param layer Порядковый номер слоя в классификаторе;
        \param local Локализация (LOCAL_LINE, LOCAL_POINT, ..., см. maptype.h);
        Вызывается после mapCreateObject(...).
        Для формирования условного знака необходимо использовать функцию
        mapAppendDraw(...).
        При ошибке возвращает ноль.
    */
    virtual long int RegisterDrawObject(HOBJ info, long int layer,
                                                   long int local) = 0;

    /*
        Создать дескриптор подобъекта в записи метрики.
        В конец записи добавляется дескриптор подобъекта.
        Выполняется контроль по длине записи и длине буфера.
        Число точек = 0, номер подобъекта = максимальный номер + 1
        (как правило, записывается порядковый номер подобъекта).
        \param info Идентификатор объекта карты в памяти;
        \returns
        При ошибке возвращает ноль.
    */
    virtual long int CreateSubject(HOBJ info) = 0;


    /*
        Запрос координаты точки объекта в прямоугольной системе
        в метрах на местности.
        \param info    Идентификатор объекта карты в памяти;
        \param number  Номер точки (начинается с 1);
        \param subject Номер подобъекта (если = 0, обрабатывается объект);
        \returns
        При ошибке возвращает ноль.
    */
    virtual double HPlane(HOBJ info,
                                     long int number  = 1,
                                     long int subject = 0) = 0;


    /*
        Редактирование координаты H точки объекта/подобъекта
        в прямоугольной системе в метрах на местности.
        \param info    Идентификатор объекта карты в памяти;
        \param h       Координата H точки в метрах;
        \param number  Номер точки (начиная с 1);
        \param subject Номер подобъекта (если = 0, обрабатывается объект);
        \returns
        При ошибке возвращает ноль.
    */
    virtual long int SetHPlane(HOBJ info, double h,
                                          long int number/* = 1*/,
                                          long int subject = 0) = 0;

    /*
        Добавить в конец метрики объекта точку.
        \param info    Идентификатор объекта карты в памяти;
        \param x,y     Координаты точки в метрах;
        \param subject Номер подобъекта (если = 0, обрабатывается объект);
        Значение координат задано в метрах на местности.
        Для изменения координаты Н необходимо далее выполнить функцию
        SetHPlane(...).
        \returns
        При ошибке возвращает ноль.
    */
    virtual long int AppendPointPlane(HOBJ info, double x, double y,
                                                 long int subject = 0) = 0;

    /*
        Запросить содержание текстовой строки.
        \param info    Идентификатор объекта карты в памяти;
        \param text    Адрес для размещения строки (ANSI);
        \param size    Длина выделенной области под строку;
        \param subject Номер подобъекта;
        \returns
        При ошибке возвращает ноль.
    */
    virtual long int GetText(HOBJ info, char * text, long int size,
                                        long int subject) = 0;

    /*
        Установить новое содержание текстовой строки.
        \param info    Идентификатор объекта карты в памяти;
        \param text    Адрес новой строки (ANSI);
        \param subject Номер подобъекта;
        \returns
        При ошибке возвращает ноль.
    */
    virtual long int PutText(HOBJ info, const char * text,
                                        long int subject) = 0;

    /*
        Запросить способ выравнивания текста по горизонтали.
        \param info    Идентификатор объекта карты в памяти;
        \param subject Номер подобъекта;
        \returns
        Возвращает значения FA_LEFT, FA_RIGHT, FA_CENTER - см. mapgdi.h.
    */
    virtual long int GetTextHorizontalAlign(HOBJ info,
                                                       long int subject)= 0;

    /*
        Запросить способ выравнивания текста по вертикали.
        \param info    Идентификатор объекта карты в памяти;
        \param subject Номер подобъекта;
        Возвращает значения FA_BOTTOM, FA_TOP, FA_BASELINE, FA_MIDDLE -
        см. mapgdi.h.
    */
    virtual long int GetTextVerticalAlign(HOBJ info, long int subject) = 0;

    /*
        Установить способ выравнивания текста по горизонтали
        (FA_LEFT, FA_RIGHT, FA_CENTER - см. mapgdi.h).
        \param info    Идентификатор объекта карты в памяти;
        \param align   Способ выравнивания текста;
        \param subject Номер подобъекта (-1 - установить всем);
        По умолчанию имеет значение FA_LEFT.
        \returns
        При успешном выполнении возвращает установленное значение.
    */
    virtual long int PutTextHorizontalAlign(HOBJ info, long int align,
                                                       long int subject) = 0;

    /*
        Установить способ выравнивания текста по вертикали
        (FA_BOTTOM, FA_TOP, FA_BASELINE, FA_MIDDLE - см. mapgdi.h).
        \param info    Идентификатор объекта карты в памяти;
        \param align   Способ выравнивания текста;
        \param subject Номер подобъекта (-1 - установить всем);
        По умолчанию имеет значение FA_BASELINE.
        \returns
        При успешном выполнении возвращает установленное значение.
    */
    virtual long int PutTextVerticalAlign(HOBJ info, long int align,
                                                     long int subject) = 0;

    /*
        Определить, являются ли значения границ видимости у объекта уникальными
        (то есть, установленными не из классификатора, а персональными для
        данного экземпляра).
        \param info Идентификатор объекта карты в памяти;
        \returns
        Если границы видимости беруться из классификатора - возвращает ноль.
    */
    virtual long int ObjectBotTopUniqueness(HOBJ info) = 0;

    /*
        Запросить/Установить диапазон масштабов видимости объекта.
        \param info  Идентификатор объекта карты в памяти;
        \returns
        При ошибке возвращает ноль.
    */
    virtual long int ObjectTopScale(HOBJ info) = 0;

    /*
        Запросить/Установить диапазон масштабов видимости объекта.
        \param scale Масштаб отображения от 1:1 до 1:40 млн.;
        \param info  Идентификатор объекта карты в памяти;
        \returns
        При ошибке возвращает ноль.
    */
    virtual long int SetObjectTopScale(HOBJ info, long int scale) = 0;

    /*
        Запросить/Установить диапазон масштабов видимости объекта.
        \param info  Идентификатор объекта карты в памяти;
        \returns
        При ошибке возвращает ноль.
    */
    virtual long int ObjectBotScale(HOBJ info) = 0;

    /*
        Запросить/Установить диапазон масштабов видимости объекта.
        \param scale Масштаб отображения от 1:1 до 1:40 млн.;
        \param info  Идентификатор объекта карты в памяти;
        \returns
        При ошибке возвращает ноль.
    */
    virtual long int SetObjectBotScale(HOBJ info, long int scale) = 0;

    /*
        Установить способ отображения метрики объекта в виде динамического сплайна.
        \param info Идентификатор объекта карты в памяти;
        \param type Тип сплайна (SPLINETYPE_SMOOTH, SPLINETYPE_POINTS);
        \returns
        При ошибке или отмене рисования сплайна возвращает ноль.
    */
    virtual long int SetObjectSpline(HOBJ info, long int type) = 0;

    /*
        Запросить способ отображения метрики объекта в виде динамического сплайна.
        \param info Идентификатор объекта карты в памяти;
        \returns
        Возвращает тип сплайна (SPLINETYPE_SMOOTH, SPLINETYPE_POINTS).
        При ошибке или отмене рисования сплайна возвращает ноль.
    */
    virtual long int GetObjectSpline(HOBJ info) = 0;

    /*
        Функция объявлена в rscapi.h.
        Запросить тип семантики по ее внешнему коду.
        Коды типов семантик - см. maptype.h (SEMTYPE).
        \param hRsc Идентификатор классификатора карты;
        \param code Внешений код семантики;
        \returns
        При ошибке возвращает ноль (символьная семантика имеет тип ноль!).
    */
    virtual  long int GetRscSemanticTypeByCode(HRSC hRsc, long int code) = 0;

/*
    Запросить значение семантической характеристики объекта.
    Значение преобразуется в символьный вид без раскодирования.
    \param info   Идентификатор объекта карты в памяти;
    \param number Последовательный номер характеристики (начиная с 1);
    \param value  Адрес размещения строки;
    \param size   Максимальная длина строки;
    \returns
    При ошибке возвращает ноль.
*/
virtual long int SemanticValue(HOBJ info, long int number,
                                      char * value, long int size) = 0;


/*
    Добавить новую характеристику в семантику объекта.
    \param info  Идентификатор объекта карты в памяти;
    \param code  Внешний код характеристики;
    \param value Адрес строки,содержащей новое значение в символьном виде;
                 числа с плавающей точкой могут иметь разделителем только
                 символ точка ".";
    \param size  Максимальная длина строки (числовые значения будут;
                 преобразовываться в двоичный вид);
    Если такая семантика была и она не повторяемая - значение заменяется.
    \returns
    При ошибке возвращает ноль, при успешном выполнении - последовательный
    номер созданной характеристики.
*/
virtual long int AppendSemantic(HOBJ info, long int code,
                                           const char * value, long int size) = 0;

/*
    Запросить количество элементов графического описания.
    \param info Идентификатор объекта карты в памяти;
    \returns
    При ошибке возвращает ноль.
*/
virtual long int DrawCount(HOBJ info) = 0;

/*
    Запросить вид элемента графического описания по его номеру
    (number - от 1 до DrawCount()).
    \param info   Идентификатор объекта карты в памяти;
    \param number Номер элемента графического описания;
    \returns
    Возвращает номер функции типа IMG_XXXXXXX (см. MAPGDI.H).
    При ошибке возвращает ноль.
*/
virtual long int DrawImage(HOBJ info, int number) = 0;

/*
    Запросить адрес параметров элемента графического описания
    по его номеру (number -  от 1 до DrawCount()).
    \param info   Идентификатор объекта карты в памяти;
    \param number Номер элемента;
    \returns
    Возвращает адрес структуры типа IMGXXXXXX, в соответствии с видом элемента
    (см. MAPGDI.H).
    \returns
    Для запроса с 0 номером возвращает адрес параметров графического описания
    объекта структуры IMGDRAW.
    \returns
    При ошибке возвращает ноль.
*/
virtual const char *DrawParameters(HOBJ info, int number) = 0;
/*
    Запросить длину параметров элемента графического описания по его номеру
    (от 1 до DrawCount()).
    \param info   Идентификатор объекта карты в памяти;
    \param number Номер элемента;
    \returns
    Для запроса с 0 номером возвращает длину параметров графического
    описания объекта.
    При ошибке возвращает ноль.
*/
virtual long int DrawLength(HOBJ info, int number) = 0;
/*
    Добавить элемент графического описания объектов.
    \param info  Идентификатор объекта карты в памяти;
    \param image Номер функции типа IMG_XXXXXXX (см. MAPGDI.H);
    \param parm  Адрес структуры типа IMGXXXXXX;
    \returns
    При ошибке возвращает ноль, иначе - число элементов в записи.
*/
virtual long int AppendDraw(HOBJ info, int image,
                                       const char * parm) = 0;

    /*
        Создать(добавить) новый лист в районе.
        \param hMap  Идентификатор открытых данных;
        \param sheet Адрес структуры формуляра листа;
        Структура LISTREGISTER описана в mapcreat.h.
        \returns
        При ошибке возвращает ноль.
    */
    virtual long int CreateList(HMAP hMap, LISTREGISTER * sheet) = 0;

    /*
        Запросить общее число объектов в листе.
        \param hMap Идентификатор открытых данных;
        \param list Номер листа;
        \returns
        При ошибке возвращает ноль.
    */
    virtual long int GetObjectCount(HMAP hMap, long int list) = 0;

    /*
        Функция объявлена в rscapi.h.
        Запросить количество объектов с заданным внешним кодом и локализацией.
        \param hRsc Идентификатор классификатора карты;
        \param excode Внешний код объекта;
        \param local Тип локализации;
        \returns
        При ошибке возвращает ноль, иначе количество объектов.
    */
    virtual  long int  GetRscObjectsCount(HRSC hRsc,
                                              long int excode,
                                              long int local) = 0;

    /*
        Сохранить данные об объекте в файле.
        \param info Идентификатор объекта карты в памяти;
        Номер листа в районе должен быть установлен.
        Предыдущее состояние объекта сохраняется в резервных файлах
        и может быть восстановлено.
        \returns
        При ошибке возвращает ноль.
    */
    virtual long int CommitObject(HOBJ info) = 0;

    /* seekapi.h
        Поиск объекта по имени листа (номенклатуре)
        и номеру объекта среди всех карт.
        \param hMap  Идентификатор открытой карты;
        \param hSite Идентификатор открытой пользовательской карты;
        \param info  Идентификатор существующего объекта,
                     в котором будет размещен результат поиска;
        \param list  Номер листа;
        \param key   Идентификатор объекта в листе;
        \returns
        При ошибке возвращает ноль.
    */
    virtual HOBJ SeekObjectInList(HMAP hMap, HSITE hSite, HOBJ info,
                                             long int list, long int key) = 0;
};
#endif	/* _MAPLIB_H */

