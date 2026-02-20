#include "mapimpl.h"

#ifdef IGIS_LATE_LINK
#include "gis_func.h"
#endif

#include "qdebug.h"
#include "global.h"

MapImpl::MapImpl(const QString &gisLibraryDirPath)
{
  m_gisLibraryDirPath = gisLibraryDirPath;
  m_mapacces = NULL;
  m_mapvecex = NULL;
  m_mapmtrex = NULL;
}

MapImpl::~MapImpl()
{
  m_mapacces->unload();
  m_mapvecex->unload();
  m_mapmtrex->unload();
  
  delete m_mapacces;
  delete m_mapvecex;
  delete m_mapmtrex;
}

QString MapImpl::init()
{
  if (!QFile::exists(m_gisLibraryDirPath)) {
      return QString("Каталог %1 не найден").arg(m_gisLibraryDirPath);
  }
  QString s_mapacces = m_gisLibraryDirPath + "/libmapacces.so";
  QString s_mapvecex = m_gisLibraryDirPath + "/libmapvecex.so";
  QString s_mapmtrex = m_gisLibraryDirPath + "/libmapmtrex.so";
  if (!QFile::exists(s_mapacces)) {
      return QString("Библиотека %1 не найдена").arg(s_mapacces);
  }
  if (!QFile::exists(s_mapvecex)) {
      return QString("Библиотека %1 не найдена").arg(s_mapvecex);
  }
  if (!QFile::exists(s_mapmtrex)) {
      return QString("Библиотека %1 не найдена").arg(s_mapmtrex);
  }

  m_mapacces = new QLibrary(s_mapacces);
  m_mapvecex = new QLibrary(s_mapvecex);
  m_mapmtrex = new QLibrary(s_mapmtrex);

  loadFunctions();

  map->MessageEnable(false);

  return "";
}

#define LOAD_FUNCTION(lib,name) name = (F##name) lib->resolve(#name); \
if (name == NULL) {qDebug("Не найдена функция %s\n",#name);};

void MapImpl::loadFunctions()
{
#ifdef IGIS_LATE_LINK
    LOAD_FUNCTION(m_mapacces, mapOpenData);
    LOAD_FUNCTION(m_mapacces, mapCloseMap);
    LOAD_FUNCTION(m_mapacces, mapCreateMapEx);
    LOAD_FUNCTION(m_mapacces, mapDeleteMap);
    LOAD_FUNCTION(m_mapacces, mapDeleteMapByName);
    LOAD_FUNCTION(m_mapacces, mapSetCommonRscPath);
    LOAD_FUNCTION(m_mapacces, mapPaintToXImage);
    LOAD_FUNCTION(m_mapacces, mapGetBackColor);
    LOAD_FUNCTION(m_mapacces, mapCloseSiteForMap);
    LOAD_FUNCTION(m_mapacces, mapOpenSiteForMap);
    LOAD_FUNCTION(m_mapacces, mapGeoToPlane);
    LOAD_FUNCTION(m_mapacces, mapPlaneToGeo);
    LOAD_FUNCTION(m_mapacces, mapPlaneToPicture);
    LOAD_FUNCTION(m_mapacces, mapGetSiteCount);
    LOAD_FUNCTION(m_mapacces, mapGetMainName);
    LOAD_FUNCTION(m_mapacces, mapGetSiteName);
    LOAD_FUNCTION(m_mapacces, mapGetSiteIdent);
    LOAD_FUNCTION(m_mapmtrex, mtrCalcAbsoluteHeight);
    LOAD_FUNCTION(m_mapacces, mapCreateSiteSelectContext);
    LOAD_FUNCTION(m_mapacces, mapDeleteSelectContext);
    LOAD_FUNCTION(m_mapacces, mapClearSelectContext);
    LOAD_FUNCTION(m_mapacces, mapCreateSiteObject);
    LOAD_FUNCTION(m_mapacces, mapFreeObject);
    LOAD_FUNCTION(m_mapacces, mapWhatObjectBySelect);
    LOAD_FUNCTION(m_mapacces, mapSemanticValueFullName);
    LOAD_FUNCTION(m_mapacces, mapSemanticNumber);
    LOAD_FUNCTION(m_mapacces, mapGetSiteViewSelect);
    LOAD_FUNCTION(m_mapacces, mapSetSiteViewSelect);
    LOAD_FUNCTION(m_mapacces, mapSelectLayer);
    LOAD_FUNCTION(m_mapacces, mapGetSiteLayerCount);
    LOAD_FUNCTION(m_mapacces, mapGetSiteLayerName);
    LOAD_FUNCTION(m_mapacces, mapSelectSemanticAppend);
    LOAD_FUNCTION(m_mapacces, mapSeekSiteSelectObject);
    LOAD_FUNCTION(m_mapacces, mapSetViewScale);
    LOAD_FUNCTION(m_mapacces, mapGetExclusiveSubject);
    LOAD_FUNCTION(m_mapacces, mapMessageEnable);
    LOAD_FUNCTION(m_mapacces, mapPointCount);
    LOAD_FUNCTION(m_mapacces, mapPolyCount);
    LOAD_FUNCTION(m_mapacces, mapXPlane);
    LOAD_FUNCTION(m_mapacces, mapYPlane);
    LOAD_FUNCTION(m_mapacces, mapSemanticAmount);
    LOAD_FUNCTION(m_mapacces, mapSemanticCode);
    LOAD_FUNCTION(m_mapacces, mapRegisterFromMapType);
    LOAD_FUNCTION(m_mapacces, mapGetAccessError);
    LOAD_FUNCTION(m_mapacces, mapGetMapX1);
    LOAD_FUNCTION(m_mapacces, mapGetMapY1);
    LOAD_FUNCTION(m_mapacces, mapGetMapX2);
    LOAD_FUNCTION(m_mapacces, mapGetMapY2);
    LOAD_FUNCTION(m_mapacces, mapGetMapInfoEx);
    LOAD_FUNCTION(m_mapacces, mapGetListCount);
    LOAD_FUNCTION(m_mapacces, mapGetMtrCount);
    LOAD_FUNCTION(m_mapacces, mapGetRstCount);
    LOAD_FUNCTION(m_mapacces, mapGetRstProjectionData);
    LOAD_FUNCTION(m_mapacces, mapRstFrameMeters);
    LOAD_FUNCTION(m_mapacces, mapGetRstLocation);
    LOAD_FUNCTION(m_mapacces, mapCheckExistenceRstLocation);
    LOAD_FUNCTION(m_mapacces, mapGetListName);
    LOAD_FUNCTION(m_mapacces, mapGetListName);
    LOAD_FUNCTION(m_mapacces, mapGetPixelWidth);
    LOAD_FUNCTION(m_mapacces, mapGetPixelHeight);
    LOAD_FUNCTION(m_mapacces, mapGetRealShowScale);

    LOAD_FUNCTION(m_mapvecex, LoadSxfToMap);
    LOAD_FUNCTION(m_mapvecex, SaveSxfFromMap);
    LOAD_FUNCTION(m_mapvecex, LoadDirToMap);
    LOAD_FUNCTION(m_mapvecex, GetInfoSxf);
    LOAD_FUNCTION(m_mapacces, mapGetSxfInfoByName);
#endif
}

bool MapImpl::useGisLibrary()
{
#ifndef IGIS_PROXY_STUB
    return true;
#else
    return false;
#endif
}

/***********************************************************************/

  // Открыть карту
  // Возвращает идентификатор открытой векторной карты (TMapAccess*)
  // mapname - имя файла MAP,
  // mode - режим чтения/записи (GENERIC_READ, GENERIC_WRITE или 0)
  // GENERIC_READ - все данные только на чтение, при этом не открываются
  // файлы \Log\name.log и \Log\name.tac - протокол работы и журнал транзакций
  // При ошибке возвращает ноль
HMAP MapImpl::OpenData(const char * mapname,
                                long int mode)
{
#ifndef IGIS_PROXY_STUB
  return mapOpenData(mapname, mode);
#else
  return 0;
#endif
}

// Закрыть все данные электронной карты
// hmap -  идентификатор открытых данных
// Идентификатор HMAP становится недействительным !
void MapImpl::CloseMap(HMAP hMap)
{
#ifndef IGIS_PROXY_STUB
  mapCloseMap(hMap);
#endif
}


// Закрыть все данные электронной карты
// hmap -  идентификатор открытых данных
// Идентификатор HMAP становится недействительным !
void MapImpl::CloseData(HMAP hMap)
{
#ifndef IGIS_PROXY_STUB
  mapCloseData(hMap);
#endif
}

  // Создать новый район (новую векторную карту)
  // mapname - полное имя файла карты
  // rscname - полное имя файла ресурсов
  // Возвращает идентификатор открытой векторной карты (TMapAccess*)
  // Структуры MAPREGISTER и LISTREGISTER описаны в mapcreat.h
  // При ошибке возвращает ноль
HMAP MapImpl::CreateMapEx(const char * mapname,
                                    const char * rscname,
                                    MAPREGISTEREX * mapreg,
                                    LISTREGISTER * listreg)
{
#ifndef IGIS_PROXY_STUB
    return mapCreateMapEx(mapname, rscname, mapreg, listreg);
#else
    return 0;
#endif
}

  // Закрыть и Удалить векторную карту (все файлы данных)
  // hmap - идентификатор открытых данных
  // После удаления идентификатор hMap не должен использоваться,
  // как после mapCloseData()
  // При ошибке возвращает ноль
long int MapImpl::DeleteMap(HMAP hMap)
 {
#ifndef IGIS_PROXY_STUB
    return mapDeleteMap(hMap);
#else
    return 0;
#endif
}

  // Удаление района работ            // 09/01/07
  // name - имя района
  // Классификатор необходимо удалить отдельно
  // При ошибке возвращает ноль
long int MapImpl::DeleteMapByName(const char * name)
 {
#ifndef IGIS_PROXY_STUB
    return mapDeleteMapByName(name);
#else
    return 0;
#endif
 }

  // Установить путь к общим файлам классификаторам (RSC)
  // При ошибке возвращает ноль
const char * MapImpl::SetCommonRscPath(const char * rscpath)
{
#ifndef IGIS_PROXY_STUB
    return mapSetCommonRscPath(rscpath);
#else
    return 0;
#endif
}

// Вывести изображение карты в XImage (массив)
 // Данная функция реализована для XWindow !
 // Описание структуры XIMAGEDESC в maptype.h
 // hmap - идентификатор открытых данных
 // x,y - координаты левого верхнего угла внутри
 // битовой области XImage для размещения изображения
 // rect - выводимый фрагмент карты
 // При ошибке в параметрах возвращает ноль
long int MapImpl::PaintToXImage(HMAP hmap,
                                     XIMAGEDESC * imagedesc,
                                     long int x, long int y,
                                     RECT * rect)
{
#ifndef IGIS_PROXY_STUB
    return mapPaintToXImage(hmap, imagedesc, x, y, rect);
#else
    return 0;
#endif
}

  // Запросить/Установить цвет фона отображаемой карты
  // hmap - идентификатор открытых данных
  // color - цвет фона
  // При изменении цвета фона необходимо перерисовать весь экран
  // При ошибке возвращает 0x0FFFFFF (белый)
COLORREF MapImpl::GetBackColor(HMAP hmap)
{
#ifndef IGIS_PROXY_STUB
    return mapGetBackColor(hmap);
#else
    return 0;
#endif
}

  // Закрыть пользовательскую карту в заданном районе работ
  // hMap - идентификатор открытой карты
  // hSite - идентификатор открытой пользовательской карты
  // Если hSite == 0, закрываются все данные обстановки
  // При ошибке возвращает ноль
long int MapImpl::CloseSiteForMap(HMAP hMap, HSITE hSite)
{
#ifndef IGIS_PROXY_STUB
    return mapCloseSiteForMap(hMap, hSite);
#else
    return 0;
#endif
}


  // Открыть пользовательскую карту в заданном районе работ
  // (добавить в цепочку пользовательских карт (в обстановку))
  // Возвращает идентификатор открытой пользовательской карты
  // hMap     - идентификатор открытой карты
  // sitename - имя открываемого файла пользовательской карты
  // mode     - режим чтения/записи (GENERIC_READ, GENERIC_WRITE
  //            или 0) GENERIC_READ - все данные только на чтение
  // При ошибке возвращает ноль
  HSITE MapImpl::OpenSiteForMap(HMAP hMap, const char * sitename, long int mode)
  {
#ifndef IGIS_PROXY_STUB
    return mapOpenSiteForMap(hMap, sitename, mode);
#else
    return 0;
#endif
}

 // Преобразование из геодезических координат в радианах
 // в метры на местности в соответствии с проекцией карты
 // (поддерживается не для всех карт !)
 // hmap - идентификатор открытых данных
 // Bx,Ly  - преобразуемые координаты
 // на входе радианы, на выходе - метры
 // При ошибке возвращает 0
 long int MapImpl::GeoToPlane(HMAP hmap,double *Bx, double *Ly)
 {
#ifndef IGIS_PROXY_STUB
    return mapGeoToPlane(hmap, Bx, Ly);
#else
    return 0;
#endif
 }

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
 long int MapImpl::PlaneToGeo(HMAP hmap,double *Bx, double *Ly)
 {
#ifndef IGIS_PROXY_STUB
    return mapPlaneToGeo(hmap, Bx, Ly);
#else
    return 0;
#endif
 }

 // Преобразование из метров на местности в пикселы на
 // изображении
 // hmap - идентификатор открытых данных
 // x,y  - преобразуемые координаты
 void MapImpl::PlaneToPicture(HMAP hmap,double * x, double * y)
 {
#ifndef IGIS_PROXY_STUB
    mapPlaneToPicture(hmap, x, y);
#endif
 }

// Загрузить карту из файла SXF
long int MapImpl::vecLoadSxfToMap(char * namesxf,
                                     char * namemap,
                                     char * namersc,
                                     HMESSAGE handle)
 {
#ifndef IGIS_PROXY_STUB
    return LoadSxfToMap(namesxf, namemap, namersc, handle);
#else
    return 0;
#endif
}

// Выгрузка из внутреннего формата в формат SXF(Windows)
long int MapImpl::vecSaveSxfFromMap(char * namemap,
                                       int list,
                                       char * namesxf,
                                       HMESSAGE handle)
 {
#ifndef IGIS_PROXY_STUB
    return SaveSxfFromMap(namemap, list, namesxf, handle);
#else
    return 0;
#endif
}

// Загрузить карту по списку DIR
long int MapImpl::vecLoadDirToMap(char* namedir,
                                     char* namemap,
                                     HMESSAGE handle)
 {
#ifndef IGIS_PROXY_STUB
    return LoadDirToMap(namedir, namemap, handle);
#else
    return 0;
#endif
 }

// Запросить паспортные данные векторной карты
// по имени файла SXF
// Структуры MAPREGISTER и LISTREGISTER описаны в mapcreat.h
// При ошибке возвращает ноль
long int MapImpl::GetSxfInfoByName(const char * name,
                                     MAPREGISTER * map,
                                     LISTREGISTER * sheet)
 {
#ifndef IGIS_PROXY_STUB
    return mapGetSxfInfoByName(name, map, sheet);
#else
    return 0;
#endif
 }

  // Запросить количество открытых пользовательских карт
  // hMap - идентификатор открытой карты
  // При ошибке возвращает ноль
long int MapImpl::GetSiteCount(HMAP hMap)
 {
#ifndef IGIS_PROXY_STUB
    return mapGetSiteCount(hMap);
#else
    return 0;
#endif
}

  // Запросить название карты
  // hMap   - идентификатор открытой основной карты
  // При ошибке возвращает пустую строку
const char * MapImpl::GetMainName(HMAP hMap)
 {
#ifndef IGIS_PROXY_STUB
    return mapGetMainName(hMap);
#else
    return 0;
#endif
 }


  // Запросить название карты
  // hMap   - идентификатор открытой основной карты
  // hSite  - идентификатор открытой пользовательской карты
  // При ошибке возвращает пустую строку
const char * MapImpl::GetSiteName(HMAP hMap,HSITE hSite)
 {
#ifndef IGIS_PROXY_STUB
    return mapGetSiteName(hMap, hSite);
#else
    return 0;
#endif
 }

  // Определить идентификатор открытой пользовательской карты
  // по ее номеру в цепочке
  // hMap   - идентификатор открытой карты
  // number - номер пользовательской карты в цепочке
  // Если number == 0, возвращается идентификатор фоновой
  // (базовой) карты, равный hMap (он может применяться вместо HSITE)!
  // При ошибке возвращает ноль
HSITE MapImpl::GetSiteIdent(HMAP hMap,long int number)
{
#ifndef IGIS_PROXY_STUB
    return mapGetSiteIdent(hMap, number);
#else
    return 0;
#endif
}

 // Вычисление значения абсолютной высоты (point->H) в заданной
 // точке (point->X,point->Y) по данным векторной карты.
 // Координаты точки задаются в метрах в системе координат
 // векторной карты.
 // В случае ошибки при вычислении высоты возвращает 0.
long int MapImpl::CalcAbsoluteHeight(HMAP /*hMap*/,XYHDOUBLE* /*point*/)
{
#ifndef IGIS_PROXY_STUB
//    return mtrCalcAbsoluteHeight(hMap, point);
    return 0;
#else
    return 0;
#endif
}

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
HSELECT MapImpl::CreateSiteSelectContext(HMAP hmap,HSITE hSite)
{
#ifndef IGIS_PROXY_STUB
    return mapCreateSiteSelectContext(hmap, hSite);
#else
    return 0;
#endif
}

  // Установить доступ ко всем видам данных
  // контекста поиска/отображения
  // select - контекст (описание условий) поиска/отображения.
  // При ошибке возвращает ноль
long int MapImpl::ClearSelectContext(HSELECT select)
{
#ifndef IGIS_PROXY_STUB
    return mapClearSelectContext(select);
#else
    return 0;
#endif
}


  // Удалить контекст (описание условий) поиска/отображения
  // объектов карты
  // select - контекст (описание условий) поиска/отображения.
void MapImpl::DeleteSelectContext(HSELECT select)
{
#ifndef IGIS_PROXY_STUB
    mapDeleteSelectContext(select);
#endif
}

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
HOBJ MapImpl::CreateSiteObject(HMAP hMap,HSITE hSite,
                                   long int kind,
                                   long int text)
{
#ifndef IGIS_PROXY_STUB
    return mapCreateSiteObject(hMap, hSite, kind, text);
#else
    return 0;
#endif
}


  // Удалить описание объекта векторной карты из памяти
  // info - идентификатор объекта карты в памяти
  // Для сохранения объекта на карте необходимо
  // до вызова mapFreeObject(...) выполнить функцию
  // mapCommitObject(...)
  // При ошибке возвращает ноль
  void MapImpl::FreeObject(HOBJ info)
  {
#ifndef IGIS_PROXY_STUB
    mapFreeObject(info);
#endif
}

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
HOBJ MapImpl::WhatObjectBySelect(HMAP hMap,HOBJ info,
                                    MAPDFRAME * frame,
                                    HSELECT select,
                                    long int flag,
                                    long int place)
{
#ifndef IGIS_PROXY_STUB
    return mapWhatObjectBySelect(hMap, info, frame, select,
                                    flag, place);
#else
    return 0;
#endif
}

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
long int MapImpl::SemanticValueFullName(HOBJ info,long int number,
                                                  char * place,long int maxsize)
{
#ifndef IGIS_PROXY_STUB
    return mapSemanticValueFullName(info, number, place, maxsize);
#else
    return 0;
#endif
}

 // Запросить последовательный номер кода семантической
 // характеристики объекта (c 1)                                   // 20/07/06
 // info    - идентификатор объекта карты в памяти
 // code    - код семантической характеристики в классификаторе
 // При ошибке возвращает ноль
long int MapImpl::SemanticNumber(HOBJ info,long int code)
{
#ifndef IGIS_PROXY_STUB
    return mapSemanticNumber(info, code);
#else
    return 0;
#endif
}

  // Запросить состав отображаемых объектов пользовательской карты
  // (для фоновой : hSite = hMap)
  // hMap   - идентификатор открытой основной карты
  // hSite  - идентификатор открытой пользовательской карты
  // select - идентификатор контекста поиска/отображения
  // в который будут помещены текущие условия отображения
  // см. mapCreateMapSelectContext(...)
  // При ошибке возвращает ноль
long int MapImpl::GetSiteViewSelect(HMAP hmap,HSITE hSite,
                                              HSELECT select)
{
#ifndef IGIS_PROXY_STUB
    return mapGetSiteViewSelect(hmap, hSite, select);
#else
    return 0;
#endif
}

  // Установить состав отображаемых объектов
  // hMap   - идентификатор открытой основной карты
  // hSite  - идентификатор открытой пользовательской карты
  // select - идентификатор контекста поиска/отображения
void MapImpl::SetSiteViewSelect(HMAP hmap,HSITE hSite,
                                          HSELECT select)
{
#ifndef IGIS_PROXY_STUB
    mapSetSiteViewSelect(hmap, hSite, select);
#endif
}

  // Установить доступ к объектам с заданным номером
  // слоя (сегмента)
  // select - контекст условий поиска
  // layer  - номер слоя(сегмента), начинается с 0 (!),
  // если равен -1 (0xFFFFFFFF), то устанавливается
  // доступ ко всем слоям сразу;
  // check  - доступность слоя (0 - нет доступа, != 0 - есть)
  // Термин Layer явлется синонимом слова Segment
void MapImpl::SelectLayer(HSELECT select, long int layer,
                              long int check)
{
#ifndef IGIS_PROXY_STUB
    mapSelectLayer(select, layer, check);
#endif
}


  // Запросить число слоев на карте
  // hMap   - идентификатор открытой основной карты
  // hSite  - идентификатор открытой пользовательской карты
  // При ошибке возвращает ноль
long int MapImpl::GetSiteLayerCount(HMAP hMap,HSITE hSite)
{
#ifndef IGIS_PROXY_STUB
    return mapGetSiteLayerCount(hMap, hSite);
#else
    return 0;
#endif
}


  // Запросить название слоя по его номеру
  // hMap   - идентификатор открытой основной карты
  // hSite  - идентификатор открытой пользовательской карты
  // number - номер слоя
  // Номер первого слоя 0
  // При ошибке возвращает пустую строку
const char * MapImpl::GetSiteLayerName(HMAP hMap,HSITE hSite,
                                                 long int number)
{
#ifndef IGIS_PROXY_STUB
    return mapGetSiteLayerName(hMap, hSite, number);
#else
    return 0;
#endif
}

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


  // Добавить условие в список
  // select - контекст условий поиска
  // code   - коды условий (1-LESS,3-MORE, ... - см. MAPTYPE.H)
  // value  - значение для условия
  // При ошибке возвращает ноль, иначе - номер условия
long int MapImpl::SelectSemanticAppend(HSELECT select,long int code,
                                           long int semcode,
                                           const char * value)
{
#ifndef IGIS_PROXY_STUB
    return mapSelectSemanticAppend(select, code, semcode, value);
#else
    return 0;
#endif
}

  // Поиск объектов по заданным условиям среди всех объектов
  // hMap   - идентификатор открытой основной карты
  // hSite  - идентификатор открытой пользовательской карты;
  // info     - идентификатор существующего объекта,
  // созданного функцией mapCreateObject() или mapCreateSiteObject(),
  // в котором будет размещен результат поиска,
  // select - условия поиска объекта,
  // flag - порядок поиска объектов (WO_FIRST, WO_NEXT...)
  // Если объект не найден - возвращает ноль
  HOBJ MapImpl::SeekSiteSelectObject(HMAP hMap,HSITE hSite,
                                             HOBJ info,HSELECT select,
                                             long int flag)
{
#ifndef IGIS_PROXY_STUB
    return mapSeekSiteSelectObject(hMap, hSite, info, select, flag);
#else
    return 0;
#endif
}


long int MapImpl::SetViewScale(HMAP hmap,long int * x,
                                         long int * y,
                                         float scale)
{
#ifndef IGIS_PROXY_STUB
    return mapSetViewScale(hmap, x, y, scale);
#else
    return 0;
#endif
}

 // Запросить замкнутость объекта/подобъекта
 // info   - идентификатор объекта карты в памяти
 // number - номер подобъекта (для объекта - равен нулю)
 // Возвращает:  0 - не замкнут, не 0 - замкнут
long int MapImpl::GetExclusiveSubject(HOBJ info, long int number)
{
#ifndef IGIS_PROXY_STUB
    return mapGetExclusiveSubject(info, number);
#else
    return 0;
#endif
}

// Разрешить/Запретить выдачу сообщений на экран
  // (серверный режим работы)
  // enable = 0  - запрет выдачи сообщений,
  // Возвращает предыдущее значение флага
long int MapImpl::MessageEnable(long int enable)
{
#ifndef IGIS_PROXY_STUB
    return mapMessageEnable(enable);
#else
    return 0;
#endif
}


 // Запрос числа точек метрики объекта/подобъекта
 // info    - идентификатор объекта карты в памяти
 // subject - номер подобъекта (если = 0, обрабатывается объект)
 // При ошибке возвращает ноль
long int MapImpl::PointCount(HOBJ info,long int subject)
{
#ifndef IGIS_PROXY_STUB
    return mapPointCount(info, subject);
#else
    return 0;
#endif
}

 // Запрос числа составных частей (подобъектов + 1)
 // info    - идентификатор объекта карты в памяти
 // Если подобъектов нет - возвращает 1 (только объект)
 // При ошибке возвращает ноль
long int MapImpl::PolyCount(HOBJ info)
{
#ifndef IGIS_PROXY_STUB
    return mapPolyCount(info);
#else
    return 0;
#endif
}

 // Запрос координаты точки объекта в прямоугольной системе
 // в метрах на местности
 // info    - идентификатор объекта карты в памяти
 // number - номер точки (начинается с 1)
 // subject - номер подобъекта (если = 0, обрабатывается объект)
 // При ошибке возвращает ноль
double MapImpl::XPlane(HOBJ info, long int number, long int subject)
{
#ifndef IGIS_PROXY_STUB
    return mapXPlane(info, number, subject);
#else
    return 0;
#endif
}

double MapImpl::YPlane(HOBJ info, long int number, long int subject)
{
#ifndef IGIS_PROXY_STUB
    return mapYPlane(info, number, subject);
#else
    return 0;
#endif
}

// Запросить число семантических характеристик у объекта
 // info  - идентификатор объекта карты в памяти
 // При ошибке возвращает ноль
long int MapImpl::SemanticAmount(HOBJ info)
{
#ifndef IGIS_PROXY_STUB
    return mapSemanticAmount(info);
#else
    return 0;
#endif
}

 // Запросить код семантической характеристики объекта
 // info    - идентификатор объекта карты в памяти
 // number  - последовательный номер характеристики (c 1)
 // При ошибке возвращает ноль
long int MapImpl::SemanticCode(HOBJ info,long int number)
{
#ifndef IGIS_PROXY_STUB
    return mapSemanticCode(info, number);
#else
    return 0;
#endif
}

  // Заполнение справочных данных в зависимости от типа карты           // 22/12/05
  // Струтктуры MAPREGISTEREX, LISTREGISTER описаны в mapcreate.h
  // При ошибке возвращает ноль
long int MapImpl::RegisterFromMapType(int maptype, MAPREGISTEREX * mapreg)
{
#ifndef IGIS_PROXY_STUB
    return mapRegisterFromMapType(maptype, mapreg);
#else
    return 0;
#endif
}

  // Запросить код ошибки последней операции доступа к данным
  // Коды ошибок - см. maperr.rh
long int MapImpl::GetAccessError()
{
#ifndef IGIS_PROXY_STUB
    return mapGetAccessError();
#else
    return 0;
#endif
}

  // Запросить прямоугольные координаты габаритов карты
  // в метрах (система координат PLANE)
  // X - снизу вверх, Y - слева направо
  // т.1 - нижний левый угол,
  // т.2 - верхний правый
  // hmap - идентификатор открытых данных
double MapImpl::GetMapX1(HMAP hmap)
{
#ifndef IGIS_PROXY_STUB
    return mapGetMapX1(hmap);
#else
    return 0;
#endif
}

double MapImpl::GetMapY1(HMAP hmap)
{
#ifndef IGIS_PROXY_STUB
    return mapGetMapY1(hmap);
#else
    return 0;
#endif
}

double MapImpl::GetMapX2(HMAP hmap)
{
#ifndef IGIS_PROXY_STUB
    return mapGetMapX2(hmap);
#else
    return 0;
#endif
}

double MapImpl::GetMapY2(HMAP hmap)
{
#ifndef IGIS_PROXY_STUB
    return mapGetMapY2(hmap);
#else
    return 0;
#endif
}


//Запросить общее число листов в районе.
//hMap Идентификатор открытых данных;
//При ошибке возвращает ноль.
long int GetListCount(HMAP hmap){
#ifndef IGIS_PROXY_STUB
    return mapGetListCount(hmap);
#else
    return 0;
#endif
}

//Запросить общее число матриц в районе.
//hMap Идентификатор открытых данных;
//При ошибке возвращает ноль.
long int GetMtrCount(HMAP hmap){
#ifndef IGIS_PROXY_STUB
    return mapGetMtrCount(hmap);
#else
    return 0;
#endif
}

//Запросить общее число растров в районе.
//hMap Идентификатор открытых данных;
//При ошибке возвращает ноль.
long int GetRstCount(HMAP hmap){
#ifndef IGIS_PROXY_STUB
    return mapGetRstCount(hmap);
#else
    return 0;
#endif
}

//Запросить данные о проекции растра.
//hMap        Идентификатор открытой векторной карты;
//number      Номер файла в цепочке;
//mapregister Адрес структуры, в которой будут размещены
//                   данные о проекции;
//При ошибке возвращает ноль.
long int GetRstProjectionData(HMAP hMap, int number,
                              MAPREGISTEREX * mapregister){
#ifndef IGIS_PROXY_STUB
    return mapGetRstProjectionData(hMap, number, mapregister);
#else
    return 0;
#endif
}

//Запросить габариты растра в метрах в районе работ.
// hMap   Идентификатор открытой векторной карты;
// number Номер файла в цепочке;
// frame  Возвращаемые габариты растра;
// При ошибке возвращает ноль.
long int GetRstFrameMeters(HMAP hMap, DFRAME *frame,
                           long int number){
#ifndef IGIS_PROXY_STUB
    return mapGetRstFrameMeters(hMap, frame, number);
#else
    return 0;
#endif
}

//Запросить привязку растра в районе работ(в метрах).
// hMap     Идентификатор открытой векторной карты;
// number Номер файла в цепочке;
// location Координаты юго-западного угла растра(в метрах);
// При ошибке возвращает ноль.
long int GetRstLocation(HMAP hMap, long int number,
                        DOUBLEPOINT * location){
#ifndef IGIS_PROXY_STUB
    return mapGetRstLocation(hMap, number, location);
#else
    return 0;
#endif
}

//Запросить флаг существования привязки растра.
// hMap   Идентификатор открытой векторной карты;
// number Номер файла в цепочке;
// При ошибке возвращает ноль.
long int CheckExistenceRstLocation(HMAP hMap,long int number){
#ifndef IGIS_PROXY_STUB
    return mapCheckExistenceRstLocation(hMap, number);
#else
    return 0;
#endif
}

long int MapImpl::GetMapInfoEx(HMAP hmap,long int sheetnumber,
                                 MAPREGISTEREX * map,
                                 LISTREGISTER * sheet)
{
#ifndef IGIS_PROXY_STUB
    return mapGetMapInfoEx(hmap, sheetnumber,  map,  sheet);
#else
    return 0;
#endif
}


//  Получение справочной информации о листе из SXF
long int MapImpl::vecGetInfoSxf(char * namesxf,
                                  INFOSXF * infosxf)
{
#ifndef IGIS_PROXY_STUB
    return GetInfoSxf(namesxf, infosxf);
#else
    return 0;
#endif
}

  // Запросить точный масштаб отображения карты
  // hmap - идентификатор открытых данных
  // Возвращает значение знаменателя масштаба
  double MapImpl::GetRealShowScale(HMAP hmap)
  {
#ifndef IGIS_PROXY_STUB
    return mapGetRealShowScale(hmap);
#else
    return 0;
#endif
  }
  
 // Запросить ширину пиксела изображения карты в метрах на местности
 // для текущего масштаба изображения                  // 22/11/06
 // При ошибке возвращает ноль
  double MapImpl::GetPixelWidth(HMAP hmap)
  {
#ifndef IGIS_PROXY_STUB
    return mapGetPixelWidth(hmap);
#else
    return 0;
#endif
  }

 // Запросить высоту пиксела изображения карты в метрах на местности
 // для текущего масштаба изображения
 // При ошибке возвращает ноль
  double MapImpl::GetPixelHeight(HMAP hmap)
  {
#ifndef IGIS_PROXY_STUB
    return mapGetPixelHeight(hmap);
#else
    return 0;
#endif
  }

  /*************************************************************************/

      /*
          Запросить путь к паспорту карты.
          \param hMap Идентификатор открытых данных;
          \returns
          При ошибке возвращает пустую строку.
      */
      const char * MapImpl::GetMapPath(HMAP hMap)
      {
    #ifndef IGIS_PROXY_STUB
        return mapGetMapPath(hMap);
    #else
        return 0;
    #endif
      }

      /*
          Запросить идентификатор классификатора карты.
          \param hMap Идентификатор открытой карты;
          \param hSite Идентификатор открытой пользовательской карты;
          \returns
          При ошибке возвращает ноль.
      */
       HRSC MapImpl::GetRscIdent(HMAP hMap,HSITE hSite)
       {
     #ifndef IGIS_PROXY_STUB
         return mapGetRscIdent(hMap, hSite);
     #else
         return 0;
     #endif
       }

      /*
          Запросить имя файла классификатора.
          \param hRsc Идентификатор классификатора карты;
          \param target Строка для размещения полного имени файла;
          \param size Размер строки;
          \returns
          При ошибке возвращает ноль.
      */
       long int MapImpl::GetRscFileName(HRSC hRsc,
                                           char * target, long int size)
       {
     #ifndef IGIS_PROXY_STUB
         return mapGetRscFileName(hRsc,target, size);
     #else
         return 0;
     #endif
       }

       /*
           Запросить общее число листов в районе.
           \param hMap Идентификатор открытых данных;
           \returns
           При ошибке возвращает ноль.
       */
       long int MapImpl::GetListCount(HMAP hMap)
       {
     #ifndef IGIS_PROXY_STUB
         return mapGetListCount(hMap);
     #else
         return 0;
     #endif
       }

       /*
           Запросить общее число растров в районе.
           \param hMap Идентификатор открытых данных;
           \returns
           При ошибке возвращает ноль.
       */
       long int MapImpl::GetRstCount(HMAP hMap)
       {
     #ifndef IGIS_PROXY_STUB
         return mapGetRstCount(hMap);
     #else
         return 0;
     #endif
       }


       //Запросить данные о проекции растра.
       //hMap        Идентификатор открытой векторной карты;
       //number      Номер файла в цепочке;
       //mapregister Адрес структуры, в которой будут размещены
       //                   данные о проекции;
       //При ошибке возвращает ноль.
       long int MapImpl::GetRstProjectionData(HMAP hMap, int number,
                                     MAPREGISTEREX * mapregister){
       #ifndef IGIS_PROXY_STUB
           return mapGetRstProjectionData(hMap, number, mapregister);
       #else
           return 0;
       #endif
       }

       //Запросить габариты растра в метрах в районе работ.
       // hMap   Идентификатор открытой векторной карты;
       // number Номер файла в цепочке;
       // frame  Возвращаемые габариты растра;
       // При ошибке возвращает ноль.
       long int MapImpl::GetRstFrameMeters(HMAP hMap, DFRAME *frame,
                                  long int number){
       #ifndef IGIS_PROXY_STUB
           return mapGetRstFrameMeters(hMap, frame, number);
       #else
           return 0;
       #endif
       }

       //Запросить привязку растра в районе работ(в метрах).
       // hMap     Идентификатор открытой векторной карты;
       // number Номер файла в цепочке;
       // location Координаты юго-западного угла растра(в метрах);
       // При ошибке возвращает ноль.
       long int MapImpl::GetRstLocation(HMAP hMap, long int number,
                               DOUBLEPOINT * location){
       #ifndef IGIS_PROXY_STUB
           return mapGetRstLocation(hMap, number, location);
       #else
           return 0;
       #endif
       }

       //Запросить флаг существования привязки растра.
       // hMap   Идентификатор открытой векторной карты;
       // number Номер файла в цепочке;
       // При ошибке возвращает ноль.
       long int MapImpl::CheckExistenceRstLocation(HMAP hMap,long int number){
       #ifndef IGIS_PROXY_STUB
           return mapCheckExistenceRstLocation(hMap, number);
       #else
           return 0;
       #endif
       }

       /*
           Запросить общее число матриц в районе.
           \param hMap Идентификатор открытых данных;
           \returns
           При ошибке возвращает ноль.
       */
       long int MapImpl::GetMtrCount(HMAP hMap)
       {
     #ifndef IGIS_PROXY_STUB
         return mapGetMtrCount(hMap);
     #else
         return 0;
     #endif
       }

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
      HOBJ MapImpl::CreateObject(HMAP hMap,long int sheetnumber,
                                           long int kind,
                                           long int text)
      {
    #ifndef IGIS_PROXY_STUB
        return mapCreateObject(hMap,sheetnumber,
                               kind,
                               text);
    #else
        return 0;
    #endif
      }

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
      HOBJ MapImpl::ReadObjectByNumber(HMAP hMap, HSITE hSite, HOBJ info,
                                                 long int list, long int object)
      {
    #ifndef IGIS_PROXY_STUB
        return mapReadObjectByNumber(hMap,  hSite, info,
                                     list, object);
    #else
        return 0;
    #endif
      }

      /*
          Запросить классификационный код объекта.
          \param info Идентификатор объекта карты в памяти;
          \returns
          При ошибке возвращает ноль (ноль допустим для нового объекта).
      */
      long int MapImpl::ObjectExcode(HOBJ info)
      {
    #ifndef IGIS_PROXY_STUB
        return mapObjectExcode(info);
    #else
        return 0;
    #endif
      }

      /*
          Запросить характер локализации объекта.
          \param info Идентификатор объекта карты в памяти;
          \returns
          При ошибке возвращает ноль (ноль допустим).
      */
      long int MapImpl::ObjectLocal(HOBJ info)
      {
    #ifndef IGIS_PROXY_STUB
        return mapObjectLocal(info);
    #else
        return 0;
    #endif
      }

      /*
          Запросить формат хранения метрики (IDSHORT2, ..., IDDOUBLE3).
          \param info Идентификатор объекта карты в памяти;
          \returns
          При ошибке возвращает ноль, иначе - тип формата хранения метрики.
      */
      long int MapImpl::GetObjectKind(HOBJ info)
      {
    #ifndef IGIS_PROXY_STUB
        return mapGetObjectKind(info);
    #else
        return 0;
    #endif
      }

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

      long int MapImpl::SetObjectKind(HOBJ info, long int kind)
      {
    #ifndef IGIS_PROXY_STUB
        return mapSetObjectKind(info, kind);
    #else
        return 0;
    #endif
      }

      /*
          Запросить уникальный номер объекта.
          \param info Идентификатор объекта карты в памяти;
          \returns
          При ошибке возвращает ноль (ноль допустим).
      */
      long int MapImpl::ObjectKey(HOBJ info)
      {
    #ifndef IGIS_PROXY_STUB
        return mapObjectKey(info);
    #else
        return 0;
    #endif
      }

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
      long int MapImpl::SetObjectKey(HOBJ info, long int number)
      {
    #ifndef IGIS_PROXY_STUB
        return mapSetObjectKey(info, number);
    #else
        return 0;
    #endif
      }

      /*
          Запрос, имеет ли объект 3-мерную метрику.
          \param info Идентификатор объекта карты в памяти;
          \returns
          Если да, возвращает ненулевое значение.
      */
      long int MapImpl::IsObject3D(HOBJ info)
      {
    #ifndef IGIS_PROXY_STUB
        return mapIsObject3D(info);
    #else
        return 0;
    #endif
      }

      /*
          Установить номер листа для нового объекта.
          \param info Идентификатор объекта карты в памяти;
          \param list Последовательный номер листа (начиная с 1);
          Обнуляет последовательный и уникальный номера объекта.
          \returns
          При ошибке возвращает ноль.
      */
      long int MapImpl::SetObjectListNumber(HOBJ info, long int list)
      {
    #ifndef IGIS_PROXY_STUB
        return mapSetObjectListNumber(info, list);
    #else
        return 0;
    #endif
      }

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
      long int MapImpl::RegisterObject(HOBJ info, long int excode,
                                                 long int local)
      {
    #ifndef IGIS_PROXY_STUB
        return mapRegisterObject(info, excode, local);
    #else
        return 0;
    #endif
      }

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
      long int MapImpl::RegisterDrawObject(HOBJ info, long int segment,
                                                 long int local)
      {
    #ifndef IGIS_PROXY_STUB
        return mapRegisterDrawObject(info, segment, local);
    #else
        return 0;
    #endif
      }

      /*
          Создать дескриптор подобъекта в записи метрики.
          В конец записи добавляется дескриптор подобъекта.
          Выполняется контроль по длине записи и длине буфера.
          Число точек, номер подобъекта = максимальный номер + 1
          (как правило, записывается порядковый номер подобъекта).
          \param info Идентификатор объекта карты в памяти;
          \returns
          При ошибке возвращает ноль.
      */
      long int MapImpl::CreateSubject(HOBJ info)
      {
    #ifndef IGIS_PROXY_STUB
        return mapCreateSubject(info);
    #else
        return 0;
    #endif
      }


      /*
          Удалить подобъект в записи метрики.
          \param info   Идентификатор объекта карты в памяти;
          \param number Номер удаляемого подобъекта (начиная с 0);
                        \warning Если равен (-1), то удаляется вся метрика объекта!

          Текущей становится первая точка объекта
          \returns
          При ошибке возвращает ноль.
      */
      long int MapImpl::DeleteSubject(HOBJ info, long int number)
      {
    #ifndef IGIS_PROXY_STUB
        return mapDeleteSubject(info, number);
    #else
        return 0;
    #endif
      }


      /*
          Запрос координаты точки объекта в прямоугольной системе
          в метрах на местности.
          \param info    Идентификатор объекта карты в памяти;
          \param number  Номер точки (начинается с 1);
          \param subject Номер подобъекта (если, обрабатывается объект);
          \returns
          При ошибке возвращает ноль.
      */
      double MapImpl::HPlane(HOBJ info,
                                       long int number,
                                       long int subject)
      {
    #ifndef IGIS_PROXY_STUB
        return mapHPlane(info, number, subject);
    #else
        return 0;
    #endif
      }


      /*
          Редактирование координаты H точки объекта/подобъекта
          в прямоугольной системе в метрах на местности.
          \param info    Идентификатор объекта карты в памяти;
          \param h       Координата H точки в метрах;
          \param number  Номер точки (начиная с 1);
          \param subject Номер подобъекта (если, обрабатывается объект);
          \returns
          При ошибке возвращает ноль.
      */
      long int MapImpl::SetHPlane(HOBJ info, double h,
                                            long int number/* = 1*/,
                                            long int subject)
      {
    #ifndef IGIS_PROXY_STUB
        return mapSetHPlane(info, h,
                            number,
                            subject);
    #else
        return 0;
    #endif
      }

      /*
          Добавить в конец метрики объекта точку.
          \param info    Идентификатор объекта карты в памяти;
          \param x,y     Координаты точки в метрах;
          \param subject Номер подобъекта (если, обрабатывается объект);
          Значение координат задано в метрах на местности.
          Для изменения координаты Н необходимо далее выполнить функцию
          SetHPlane(...).
          \returns
          При ошибке возвращает ноль.
      */
      long int MapImpl::AppendPointPlane(HOBJ info, double x, double y,
                                                   long int subject)
      {
    #ifndef IGIS_PROXY_STUB
        return mapAppendPointPlane(info, x, y,
                                   subject);
    #else
        return 0;
    #endif
      }

      /*
          Запросить содержание текстовой строки.
          \param info    Идентификатор объекта карты в памяти;
          \param text    Адрес для размещения строки (ANSI);
          \param size    Длина выделенной области под строку;
          \param subject Номер подобъекта;
          \returns
          При ошибке возвращает ноль.
      */
      long int MapImpl::GetText(HOBJ info, char * text, long int size,
                                          long int subject)
      {
    #ifndef IGIS_PROXY_STUB
        return mapGetText(info, text, size,
                          subject);
    #else
        return 0;
    #endif
      }

      /*
          Установить новое содержание текстовой строки.
          \param info    Идентификатор объекта карты в памяти;
          \param text    Адрес новой строки (ANSI);
          \param subject Номер подобъекта;
          \returns
          При ошибке возвращает ноль.
      */
      long int MapImpl::PutText(HOBJ info, const char * text,
                                          long int subject)
      {
    #ifndef IGIS_PROXY_STUB
        return mapPutText(info, text,
                          subject);
    #else
        return 0;
    #endif
      }

      /*
          Запросить способ выравнивания текста по горизонтали.
          \param info    Идентификатор объекта карты в памяти;
          \param subject Номер подобъекта;
          \returns
          Возвращает значения FA_LEFT, FA_RIGHT, FA_CENTER - см. mapgdi.h.
      */
      long int MapImpl::GetTextHorizontalAlign(HOBJ info,
                                                         long int subject)
      {
    #ifndef IGIS_PROXY_STUB
        return mapGetTextHorizontalAlign(info, subject);
    #else
        return 0;
    #endif
      }

      /*
          Запросить способ выравнивания текста по вертикали.
          \param info    Идентификатор объекта карты в памяти;
          \param subject Номер подобъекта;
          Возвращает значения FA_BOTTOM, FA_TOP, FA_BASELINE, FA_MIDDLE -
          см. mapgdi.h.
      */
      long int MapImpl::GetTextVerticalAlign(HOBJ info, long int subject)
      {
    #ifndef IGIS_PROXY_STUB
        return mapGetTextVerticalAlign(info, subject);
    #else
        return 0;
    #endif
      }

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
      long int MapImpl::PutTextHorizontalAlign(HOBJ info, long int align,
                                                         long int subject)
      {
    #ifndef IGIS_PROXY_STUB
        return mapPutTextHorizontalAlign(info, align, subject);
    #else
        return 0;
    #endif
      }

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
      long int MapImpl::PutTextVerticalAlign(HOBJ info, long int align,
                                                       long int subject)
      {
    #ifndef IGIS_PROXY_STUB
        return mapPutTextVerticalAlign(info,align, subject);
    #else
        return 0;
    #endif
      }

      /*
          Определить, являются ли значения границ видимости у объекта уникальными
          (то есть, установленными не из классификатора, а персональными для
          данного экземпляра).
          \param info Идентификатор объекта карты в памяти;
          \returns
          Если границы видимости беруться из классификатора - возвращает ноль.
      */
      long int MapImpl::ObjectBotTopUniqueness(HOBJ info)
      {
    #ifndef IGIS_PROXY_STUB
        return mapObjectBotTopUniqueness(info);
    #else
        return 0;
    #endif
      }

      /*
          Запросить/Установить диапазон масштабов видимости объекта.
          \param info  Идентификатор объекта карты в памяти;
          \returns
          При ошибке возвращает ноль.
      */
      long int MapImpl::ObjectTopScale(HOBJ info)
      {
    #ifndef IGIS_PROXY_STUB
        return mapObjectTopScale(info);
    #else
        return 0;
    #endif
      }

      /*
          Запросить/Установить диапазон масштабов видимости объекта.
          \param scale Масштаб отображения от 1:1 до 1:40 млн.;
          \param info  Идентификатор объекта карты в памяти;
          \returns
          При ошибке возвращает ноль.
      */
      long int MapImpl::SetObjectTopScale(HOBJ info, long int scale)
      {
    #ifndef IGIS_PROXY_STUB
        return mapSetObjectTopScale(info, scale);
    #else
        return 0;
    #endif
      }

      /*
          Запросить/Установить диапазон масштабов видимости объекта.
          \param info  Идентификатор объекта карты в памяти;
          \returns
          При ошибке возвращает ноль.
      */
      long int MapImpl::ObjectBotScale(HOBJ info)
      {
    #ifndef IGIS_PROXY_STUB
        return mapObjectBotScale(info);
    #else
        return 0;
    #endif
      }

      /*
          Запросить/Установить диапазон масштабов видимости объекта.
          \param scale Масштаб отображения от 1:1 до 1:40 млн.;
          \param info  Идентификатор объекта карты в памяти;
          \returns
          При ошибке возвращает ноль.
      */
      long int MapImpl::SetObjectBotScale(HOBJ info, long int scale)
      {
    #ifndef IGIS_PROXY_STUB
        return mapSetObjectBotScale(info, scale);
    #else
        return 0;
    #endif
      }

      /*
          Установить способ отображения метрики объекта в виде динамического сплайна.
          \param info Идентификатор объекта карты в памяти;
          \param type Тип сплайна (SPLINETYPE_SMOOTH, SPLINETYPE_POINTS);
          \returns
          При ошибке или отмене рисования сплайна возвращает ноль.
      */
      long int MapImpl::SetObjectSpline(HOBJ info, long int type)
      {
    #ifndef IGIS_PROXY_STUB
        return mapSetObjectSpline(info, type);
    #else
        return 0;
    #endif
      }

      /*
          Запросить способ отображения метрики объекта в виде динамического сплайна.
          \param info Идентификатор объекта карты в памяти;
          \returns
          Возвращает тип сплайна (SPLINETYPE_SMOOTH, SPLINETYPE_POINTS).
          При ошибке или отмене рисования сплайна возвращает ноль.
      */
      long int MapImpl::GetObjectSpline(HOBJ info)
      {
    #ifndef IGIS_PROXY_STUB
        return mapGetObjectSpline(info);
    #else
        return 0;
    #endif
      }

      /*
          Функция объявлена в rscapi.h.
          Запросить тип семантики по ее внешнему коду.
          Коды типов семантик - см. maptype.h (SEMTYPE).
          \param hRsc Идентификатор классификатора карты;
          \param code Внешений код семантики;
          \returns
          При ошибке возвращает ноль (символьная семантика имеет тип ноль!).
      */
       long int MapImpl::GetRscSemanticTypeByCode(HRSC hRsc, long int code)
       {
     #ifndef IGIS_PROXY_STUB
         return mapGetRscSemanticTypeByCode(hRsc, code);
     #else
         return 0;
     #endif
       }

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
  long int MapImpl::SemanticValue(HOBJ info, long int number,
                                        char * value, long int size)

  {
#ifndef IGIS_PROXY_STUB
    return mapSemanticValue(info, number,
                           value, size);
#else
    return 0;
#endif
  }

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
  long int MapImpl::AppendSemantic(HOBJ info, long int code,
                                             const char * value, long int size)
  {
#ifndef IGIS_PROXY_STUB
    return mapAppendSemantic(info, code,
                             value, size);
#else
    return 0;
#endif
  }

  /*
      Запросить количество элементов графического описания.
      \param info Идентификатор объекта карты в памяти;
      \returns
      При ошибке возвращает ноль.
  */
  long int MapImpl::DrawCount(HOBJ info)
  {
#ifndef IGIS_PROXY_STUB
    return mapDrawCount(info);
#else
    return 0;
#endif
  }

  /*
      Запросить вид элемента графического описания по его номеру
      (number - от 1 до DrawCount()).
      \param info   Идентификатор объекта карты в памяти;
      \param number Номер элемента графического описания;
      \returns
      Возвращает номер функции типа IMG_XXXXXXX (см. MAPGDI.H).
      При ошибке возвращает ноль.
  */
  long int MapImpl::DrawImage(HOBJ info, int number)
  {
#ifndef IGIS_PROXY_STUB
    return mapDrawImage(info, number);
#else
    return 0;
#endif
  }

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
  const char * MapImpl::DrawParameters(HOBJ info, int number)
  {
#ifndef IGIS_PROXY_STUB
    return mapDrawParameters(info, number);
#else
    return 0;
#endif
  }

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
  long int MapImpl::DrawLength(HOBJ info, int number)
  {
#ifndef IGIS_PROXY_STUB
    return mapDrawLength(info, number);
#else
    return 0;
#endif
  }

  /*
      Добавить элемент графического описания объектов.
      \param info  Идентификатор объекта карты в памяти;
      \param image Номер функции типа IMG_XXXXXXX (см. MAPGDI.H);
      \param parm  Адрес структуры типа IMGXXXXXX;
      \returns
      При ошибке возвращает ноль, иначе - число элементов в записи.
  */
  long int MapImpl::AppendDraw(HOBJ info, int image,
                                         const char * parm)
  {
#ifndef IGIS_PROXY_STUB
    return mapAppendDraw(info, image,
                         parm);
#else
    return 0;
#endif
  }

  /*
      Создать(добавить) новый лист в районе.
      \param hMap  Идентификатор открытых данных;
      \param sheet Адрес структуры формуляра листа;
      Структура LISTREGISTER описана в mapcreat.h.
      \returns
      При ошибке возвращает ноль.
  */
  long int MapImpl::CreateList(HMAP hMap, LISTREGISTER * sheet)
  {
#ifndef IGIS_PROXY_STUB
    return mapCreateList(hMap, sheet);
#else
    return 0;
#endif
  }

  /*
      Запросить общее число объектов в листе.
      \param hMap Идентификатор открытых данных;
      \param list Номер листа;
      \returns
      При ошибке возвращает ноль.
  */
  long int MapImpl::GetObjectCount(HMAP hMap, long int list)
  {
#ifndef IGIS_PROXY_STUB
    return mapGetObjectCount(hMap, list);
#else
    return 0;
#endif
  }

  /*
      Функция объявлена в rscapi.h.
      Запросить количество объектов с заданным внешним кодом и локализацией.
      \param hRsc Идентификатор классификатора карты;
      \param excode Внешний код объекта;
      \param local Тип локализации;
      \returns
      При ошибке возвращает ноль, иначе количество объектов.
  */
  long int  MapImpl::GetRscObjectsCount(HRSC hRsc,
                                            long int excode,
                                            long int local)
  {
#ifndef IGIS_PROXY_STUB
    return mapGetRscObjectsCount(hRsc,
                                 excode,
                                 local);
#else
    return 0;
#endif
  }

  /*
      Сохранить данные об объекте в файле.
      \param info Идентификатор объекта карты в памяти;
      Номер листа в районе должен быть установлен.
      Предыдущее состояние объекта сохраняется в резервных файлах
      и может быть восстановлено.
      \returns
      При ошибке возвращает ноль.
  */
  long int MapImpl::CommitObject(HOBJ info)
  {
#ifndef IGIS_PROXY_STUB
    return mapCommitObject(info);
#else
    return 0;
#endif
  }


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
  HOBJ MapImpl::SeekObjectInList(HMAP hMap, HSITE hSite, HOBJ info,
                                           long int list, long int key)
  {
#ifndef IGIS_PROXY_STUB
    return mapSeekObjectInList( hMap, hSite, info,
                              list, key);
#else
    return 0;
#endif
  }
