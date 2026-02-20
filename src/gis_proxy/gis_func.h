#ifndef _GIS_FUNC_H
#define	_GIS_FUNC_H

  // Открыть карту
  // Возвращает идентификатор открытой векторной карты (TMapAccess*)
  // mapname - имя файла MAP,
  // mode - режим чтения/записи (GENERIC_READ, GENERIC_WRITE или 0)
  // GENERIC_READ - все данные только на чтение, при этом не открываются
  // файлы \Log\name.log и \Log\name.tac - протокол работы и журнал транзакций
  // При ошибке возвращает ноль

//    typedef IDMClassFactory * (*F_getDMManagerFactory)();
//    F_getDMManagerFactory Func1 = (F_getDMManagerFactory) QLibrary::resolve(dmmanagerlibName, "getDMManagerFactory");
typedef HMAP (*FmapOpenData)(const char * mapname, long int mode);
FmapOpenData mapOpenData;

  // Закрыть все данные электронной карты
  // hmap -  идентификатор открытых данных
  // Идентификатор HMAP становится недействительным !
typedef void (*FmapCloseMap)(HMAP hMap);
FmapCloseMap mapCloseMap;

  // Создать новый район (новую векторную карту)
  // mapname - полное имя файла карты
  // rscname - полное имя файла ресурсов
  // Возвращает идентификатор открытой векторной карты (TMapAccess*)
  // Структуры MAPREGISTER и LISTREGISTER описаны в mapcreat.h
  // При ошибке возвращает ноль
typedef HMAP (*FmapCreateMapEx)(const char * mapname,
                                    const char * rscname,
                                    MAPREGISTEREX * mapreg,
                                    LISTREGISTER * listreg);
FmapCreateMapEx mapCreateMapEx;

  // Закрыть и Удалить векторную карту (все файлы данных)
  // hmap - идентификатор открытых данных
  // После удаления идентификатор hMap не должен использоваться,
  // как после mapCloseData()
  // При ошибке возвращает ноль
typedef long int (*FmapDeleteMap)(HMAP hMap);
FmapDeleteMap mapDeleteMap;

  // Удаление района работ            // 09/01/07
  // name - имя района
  // Классификатор необходимо удалить отдельно
  // При ошибке возвращает ноль
typedef long int (*FmapDeleteMapByName)(const char * name);
FmapDeleteMapByName mapDeleteMapByName;

  // Установить путь к общим файлам классификаторам (RSC)
  // При ошибке возвращает ноль
typedef const char * (*FmapSetCommonRscPath)(const char * rscpath);
FmapSetCommonRscPath mapSetCommonRscPath;

 // Вывести изображение карты в XImage (массив)
 // Данная функция реализована для XWindow !
 // Описание структуры XIMAGEDESC в maptype.h
 // hmap - идентификатор открытых данных
 // x,y - координаты левого верхнего угла внутри
 // битовой области XImage для размещения изображения
 // rect - выводимый фрагмент карты
 // При ошибке в параметрах возвращает ноль
typedef long int (*FmapPaintToXImage)(HMAP hmap,
                                     XIMAGEDESC * imagedesc,
                                     long int x, long int y,
                                     RECT * rect);
FmapPaintToXImage mapPaintToXImage;
  // Запросить/Установить цвет фона отображаемой карты
  // hmap - идентификатор открытых данных
  // color - цвет фона
  // При изменении цвета фона необходимо перерисовать весь экран
  // При ошибке возвращает 0x0FFFFFF (белый)
typedef COLORREF (*FmapGetBackColor)(HMAP hmap);
FmapGetBackColor mapGetBackColor;


  // Закрыть пользовательскую карту в заданном районе работ
  // hMap - идентификатор открытой карты
  // hSite - идентификатор открытой пользовательской карты
  // Если hSite == 0, закрываются все данные обстановки
  // При ошибке возвращает ноль
typedef long int (*FmapCloseSiteForMap)(HMAP hMap, HSITE hSite);
FmapCloseSiteForMap mapCloseSiteForMap;

  // Открыть пользовательскую карту в заданном районе работ
  // (добавить в цепочку пользовательских карт (в обстановку))
  // Возвращает идентификатор открытой пользовательской карты
  // hMap     - идентификатор открытой карты
  // sitename - имя открываемого файла пользовательской карты
  // mode     - режим чтения/записи (GENERIC_READ, GENERIC_WRITE
  //            или 0) GENERIC_READ - все данные только на чтение
  // При ошибке возвращает ноль
typedef HSITE (*FmapOpenSiteForMap)(HMAP hMap, const char * sitename,
                                    long int mode);
FmapOpenSiteForMap mapOpenSiteForMap;

 // Преобразование из геодезических координат в радианах
 // в метры на местности в соответствии с проекцией карты
 // (поддерживается не для всех карт !)
 // hmap - идентификатор открытых данных
 // Bx,Ly  - преобразуемые координаты
 // на входе радианы, на выходе - метры
 // При ошибке возвращает 0
typedef long int (*FmapGeoToPlane)(HMAP hmap,double *Bx, double *Ly);
FmapGeoToPlane mapGeoToPlane;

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
typedef long int (*FmapPlaneToGeo)(HMAP hmap,double *Bx, double *Ly);
FmapPlaneToGeo mapPlaneToGeo;

 // Преобразование из метров на местности в пикселы на
 // изображении
 // hmap - идентификатор открытых данных
 // x,y  - преобразуемые координаты
typedef void (*FmapPlaneToPicture)(HMAP hmap,double * x, double * y);
FmapPlaneToPicture mapPlaneToPicture;

  // Загрузить карту из файла SXF
typedef long int (*FLoadSxfToMap)(char * namesxf,
                                     char * namemap,
                                     char * namersc,
                                     HMESSAGE handle);
FLoadSxfToMap LoadSxfToMap;

// Выгрузка из внутреннего формата в формат SXF(Windows)
// ----------------------------------------------------------------
typedef long int (*FSaveSxfFromMap)(char * namemap,
                                       int list,
                                       char * namesxf,
                                       HMESSAGE handle);
FSaveSxfFromMap SaveSxfFromMap;


// Загрузить карту по списку DIR
typedef long int (*FLoadDirToMap)(char* namedir,
                                     char* namemap,
                                     HMESSAGE handle);
FLoadDirToMap LoadDirToMap;

// Запросить паспортные данные векторной карты
// по имени файла SXF
// Структуры MAPREGISTER и LISTREGISTER описаны в mapcreat.h
// При ошибке возвращает ноль
typedef long int (*FmapGetSxfInfoByName)(const char * name,
                                     MAPREGISTER * map,
                                     LISTREGISTER * sheet);
FmapGetSxfInfoByName mapGetSxfInfoByName;

//  Получение справочной информации о листе из SXF
 typedef long int (*FGetInfoSxf)(char * namesxf,
                                  INFOSXF * infosxf);
FGetInfoSxf GetInfoSxf;


  // Запросить количество открытых пользовательских карт
  // hMap - идентификатор открытой карты
  // При ошибке возвращает ноль
typedef long int (*FmapGetSiteCount)(HMAP hMap);
FmapGetSiteCount mapGetSiteCount;

  // Запросить название карты
  // hMap   - идентификатор открытой основной карты
  // При ошибке возвращает пустую строку
typedef const char * (*FmapGetMainName)(HMAP hMap);
FmapGetMainName mapGetMainName;

  // Запросить название карты
  // hMap   - идентификатор открытой основной карты
  // hSite  - идентификатор открытой пользовательской карты
  // При ошибке возвращает пустую строку
typedef const char * (*FmapGetSiteName)(HMAP hMap,HSITE hSite);
FmapGetSiteName mapGetSiteName;

  // Определить идентификатор открытой пользовательской карты
  // по ее номеру в цепочке
  // hMap   - идентификатор открытой карты
  // number - номер пользовательской карты в цепочке
  // Если number == 0, возвращается идентификатор фоновой
  // (базовой) карты, равный hMap (он может применяться вместо HSITE)!
  // При ошибке возвращает ноль
typedef HSITE (*FmapGetSiteIdent)(HMAP hMap,long int number);
FmapGetSiteIdent mapGetSiteIdent;

 // Вычисление значения абсолютной высоты (point->H) в заданной
 // точке (point->X,point->Y) по данным векторной карты.
 // Координаты точки задаются в метрах в системе координат
 // векторной карты.
 // В случае ошибки при вычислении высоты возвращает 0.
typedef long int (*FmtrCalcAbsoluteHeight)(HMAP hMap,XYHDOUBLE* point);
FmtrCalcAbsoluteHeight mtrCalcAbsoluteHeight;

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
typedef HSELECT (*FmapCreateSiteSelectContext)(HMAP hmap,HSITE hSite);
FmapCreateSiteSelectContext mapCreateSiteSelectContext;

  // Удалить контекст (описание условий) поиска/отображения
  // объектов карты
  // select - контекст (описание условий) поиска/отображения.
typedef void (*FmapDeleteSelectContext)(HSELECT select);
FmapDeleteSelectContext mapDeleteSelectContext;

  // Установить доступ ко всем видам данных
  // контекста поиска/отображения
  // select - контекст (описание условий) поиска/отображения.
  // При ошибке возвращает ноль
typedef long int (*FmapClearSelectContext)(HSELECT select);
FmapClearSelectContext mapClearSelectContext;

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
typedef HOBJ (*FmapCreateSiteObject)(HMAP hMap,HSITE hSite,
                                   long int kind,
                                   long int text);
FmapCreateSiteObject mapCreateSiteObject;

  // Удалить описание объекта векторной карты из памяти
  // info - идентификатор объекта карты в памяти
  // Для сохранения объекта на карте необходимо
  // до вызова mapFreeObject(...) выполнить функцию
  // mapCommitObject(...)
  // При ошибке возвращает ноль
typedef void (*FmapFreeObject)(HOBJ info);
FmapFreeObject mapFreeObject;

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
typedef HOBJ (*FmapWhatObjectBySelect)(HMAP hMap,HOBJ info,
                                    MAPDFRAME * frame,
                                    HSELECT select,
                                    long int flag,
                                    long int place);
FmapWhatObjectBySelect mapWhatObjectBySelect;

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
typedef long int (*FmapSemanticValueFullName)(HOBJ info,long int number,
                                                  char * place,long int maxsize);
FmapSemanticValueFullName mapSemanticValueFullName;

 // Запросить последовательный номер кода семантической
 // характеристики объекта (c 1)                                   // 20/07/06
 // info    - идентификатор объекта карты в памяти
 // code    - код семантической характеристики в классификаторе
 // При ошибке возвращает ноль
typedef long int (*FmapSemanticNumber)(HOBJ info,long int code);
FmapSemanticNumber mapSemanticNumber;

  // Запросить состав отображаемых объектов пользовательской карты
  // (для фоновой : hSite = hMap)
  // hMap   - идентификатор открытой основной карты
  // hSite  - идентификатор открытой пользовательской карты
  // select - идентификатор контекста поиска/отображения
  // в который будут помещены текущие условия отображения
  // см. mapCreateMapSelectContext(...)
  // При ошибке возвращает ноль
typedef long int (*FmapGetSiteViewSelect)(HMAP hmap,HSITE hSite,
                                              HSELECT select);
FmapGetSiteViewSelect mapGetSiteViewSelect;

  // Установить состав отображаемых объектов
  // hMap   - идентификатор открытой основной карты
  // hSite  - идентификатор открытой пользовательской карты
  // select - идентификатор контекста поиска/отображения
typedef void (*FmapSetSiteViewSelect)(HMAP hmap,HSITE hSite,
                                          HSELECT select);
FmapSetSiteViewSelect mapSetSiteViewSelect;

  // Установить доступ к объектам с заданным номером
  // слоя (сегмента)
  // select - контекст условий поиска
  // layer  - номер слоя(сегмента), начинается с 0 (!),
  // если равен -1 (0xFFFFFFFF), то устанавливается
  // доступ ко всем слоям сразу;
  // check  - доступность слоя (0 - нет доступа, != 0 - есть)
  // Термин Layer явлется синонимом слова Segment
typedef void (*FmapSelectLayer)(HSELECT select, long int layer,
                              long int check);
FmapSelectLayer mapSelectLayer;

  // Запросить число слоев на карте
  // hMap   - идентификатор открытой основной карты
  // hSite  - идентификатор открытой пользовательской карты
  // При ошибке возвращает ноль
typedef long int (*FmapGetSiteLayerCount)(HMAP hMap,HSITE hSite);
FmapGetSiteLayerCount mapGetSiteLayerCount;

  // Запросить название слоя по его номеру
  // hMap   - идентификатор открытой основной карты
  // hSite  - идентификатор открытой пользовательской карты
  // number - номер слоя
  // Номер первого слоя 0
  // При ошибке возвращает пустую строку
typedef const char * (*FmapGetSiteLayerName)(HMAP hMap,HSITE hSite,
                                                 long int number);
FmapGetSiteLayerName mapGetSiteLayerName;

  // Добавить условие в список
  // select - контекст условий поиска
  // code   - коды условий (1-LESS,3-MORE, ... - см. MAPTYPE.H)
  // value  - значение для условия
  // При ошибке возвращает ноль, иначе - номер условия
typedef long int (*FmapSelectSemanticAppend)(HSELECT select,long int code,
                                           long int semcode,
                                           const char * value);
FmapSelectSemanticAppend mapSelectSemanticAppend;

  // Поиск объектов по заданным условиям среди всех объектов
  // hMap   - идентификатор открытой основной карты
  // hSite  - идентификатор открытой пользовательской карты
  // info     - идентификатор существующего объекта,
  // созданного функцией mapCreateObject() или mapCreateSiteObject(),
  // в котором будет размещен результат поиска,
  // select - условия поиска объекта,
  // flag - порядок поиска объектов (WO_FIRST, WO_NEXT...)
  // Если объект не найден - возвращает ноль
typedef HOBJ (*FmapSeekSiteSelectObject)(HMAP hMap,HSITE hSite,
                                             HOBJ info,HSELECT select,
                                             long int flag);
FmapSeekSiteSelectObject mapSeekSiteSelectObject;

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
typedef long int (*FmapSetViewScale)(HMAP hmap,long int * x,
                                         long int * y,
                                         float scale);
FmapSetViewScale mapSetViewScale;

 // Запросить замкнутость объекта/подобъекта
 // info   - идентификатор объекта карты в памяти
 // number - номер подобъекта (для объекта - равен нулю)
 // Возвращает:  0 - не замкнут, не 0 - замкнут
typedef long int (*FmapGetExclusiveSubject)(HOBJ info, long int number);
FmapGetExclusiveSubject mapGetExclusiveSubject;

  // Разрешить/Запретить выдачу сообщений на экран
  // (серверный режим работы)
  // enable = 0  - запрет выдачи сообщений,
  // Возвращает предыдущее значение флага
typedef long int (*FmapMessageEnable)(long int enable);
FmapMessageEnable mapMessageEnable;

 // Запрос числа точек метрики объекта/подобъекта
 // info    - идентификатор объекта карты в памяти
 // subject - номер подобъекта (если = 0, обрабатывается объект)
 // При ошибке возвращает ноль
typedef long int (*FmapPointCount)(HOBJ info,long int subject);
FmapPointCount mapPointCount;

 // Запрос числа составных частей (подобъектов + 1)
 // info    - идентификатор объекта карты в памяти
 // Если подобъектов нет - возвращает 1 (только объект)
 // При ошибке возвращает ноль
typedef long int (*FmapPolyCount)(HOBJ info);
FmapPolyCount mapPolyCount;

 // Запрос координаты точки объекта в прямоугольной системе
 // в метрах на местности
 // info    - идентификатор объекта карты в памяти
 // number - номер точки (начинается с 1)
 // subject - номер подобъекта (если = 0, обрабатывается объект)
 // При ошибке возвращает ноль
typedef double (*FmapXPlane)(HOBJ info, long int number,
                                    long int subject);
FmapXPlane mapXPlane;
typedef double (*FmapYPlane)(HOBJ info,
                                 long int number,
                                 long int subject);
FmapYPlane mapYPlane;

 // Запросить число семантических характеристик у объекта
 // info  - идентификатор объекта карты в памяти
 // При ошибке возвращает ноль
typedef long int (*FmapSemanticAmount)(HOBJ info);
FmapSemanticAmount mapSemanticAmount;

 // Запросить код семантической характеристики объекта
 // info    - идентификатор объекта карты в памяти
 // number  - последовательный номер характеристики (c 1)
 // При ошибке возвращает ноль
typedef long int (*FmapSemanticCode)(HOBJ info,long int number);
 FmapSemanticCode mapSemanticCode;

  // Заполнение справочных данных в зависимости от типа карты           // 22/12/05
  // Струтктуры MAPREGISTEREX, LISTREGISTER описаны в mapcreate.h
  // При ошибке возвращает ноль
typedef long int (*FmapRegisterFromMapType)(int maptype, MAPREGISTEREX * mapreg);
FmapRegisterFromMapType mapRegisterFromMapType;

  // Запросить код ошибки последней операции доступа к данным
  // Коды ошибок - см. maperr.rh
typedef long int (*FmapGetAccessError)();
FmapGetAccessError mapGetAccessError;


  // Запросить прямоугольные координаты габаритов карты
  // в метрах (система координат PLANE)
  // X - снизу вверх, Y - слева направо
  // т.1 - нижний левый угол,
  // т.2 - верхний правый
  // hmap - идентификатор открытых данных
typedef double (*FmapGetMapX1)(HMAP hmap);
FmapGetMapX1 mapGetMapX1;
typedef double (*FmapGetMapY1)(HMAP hmap);
FmapGetMapY1 mapGetMapY1;
typedef double (*FmapGetMapX2)(HMAP hmap);
FmapGetMapX2 mapGetMapX2;
typedef double (*FmapGetMapY2)(HMAP hmap);
FmapGetMapY2 mapGetMapY2;

  // Запросить паспортные данные векторной карты
  // Структуры MAPREGISTER и LISTREGISTER описаны в mapcreat.h
  // hmap - идентификатор открытых данных
  // sheetnumber - номер листа карты для
  // которого запрашиваются паспортные данные
  // При ошибке возвращает ноль
typedef long int (*FmapGetMapInfoEx)(HMAP hmap,long int sheetnumber,   //15/09/03
                                 MAPREGISTEREX * map,
                                 LISTREGISTER * sheet);
FmapGetMapInfoEx mapGetMapInfoEx;

// Запросить общее число листов в районе
 typedef long int (*FmapGetListCount)(HMAP hMap);
 FmapGetListCount mapGetListCount;

 // Запросить общее число матриц в районе
  typedef long int (*FmapGetMtrCount)(HMAP hMap);
  FmapGetMtrCount mapGetMtrCount;

  // Запросить общее число растров в районе
   typedef long int (*FmapGetRstCount)(HMAP hMap);
   FmapGetRstCount mapGetRstCount;

  // Запросить данные о проекции растра
   typedef long int (*FmapGetRstProjectionData)(HMAP hMap, int number,
                                           MAPREGISTEREX * mapregister);
   FmapGetRstProjectionData mapGetRstProjectionData;

   // Запросить габариты растра в метрах в районе работ
   typedef long int (*FmapRstFrameMeters)(HMAP hMap, DFRAME *frame,
                                         long int number);
   FmapRstFrameMeters mapRstFrameMeters;

   // Запросить привязку растра в районе работ(в метрах)
   typedef long int (*FmapGetRstLocation)(HMAP hMap, long int number,
                                         DOUBLEPOINT * location);
   FmapGetRstLocation mapGetRstLocation;

   // Запросить флаг существования привязки растра
   typedef long int (*FmapCheckExistenceRstLocation)(HMAP hMap,long int number);
   FmapCheckExistenceRstLocation mapCheckExistenceRstLocation;

  typedef const char * (*FmapGetListName)(HMAP hMap, long int number);
  FmapGetListName mapGetListName;

  // Запросить точный масштаб отображения карты
  // hmap - идентификатор открытых данных
  // Возвращает значение знаменателя масштаба
  typedef double (*FmapGetRealShowScale)(HMAP hmap);
  FmapGetRealShowScale mapGetRealShowScale;
  
 // Запросить ширину пиксела изображения карты в метрах на местности
 // для текущего масштаба изображения                  // 22/11/06
 // При ошибке возвращает ноль
  typedef double (*FmapGetPixelWidth)(HMAP hMap);
  FmapGetPixelWidth mapGetPixelWidth;

 // Запросить высоту пиксела изображения карты в метрах на местности
 // для текущего масштаба изображения
 // При ошибке возвращает ноль
  typedef double (*FmapGetPixelHeight)(HMAP hMap);
  FmapGetPixelHeight mapGetPixelHeight;
  
#endif	/* _GIS_FUNC_H */

