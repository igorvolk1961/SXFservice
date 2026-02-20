#ifndef SXF3_H_INCLUDED
#define SXF3_H_INCLUDED

        //  ПАСПОРТ ФАЙЛА ФОРМАТА  "SXF3"


#pragma pack(push, 1)
typedef  struct {
                                // ИДЕНТИФИКАТОР ФАЙЛА
int   SxfLabel         ;  // 0x00465853 (SXF)
int   PassportLength   ;  // ДЛИНА ПАСПОРТА В БАЙТАХ
unsigned short int   Edition ;  // 0x0231
unsigned int   CheckSum;  // КОНТРОЛЬНАЯ СУММА ФАЙЛА
char        CreationDate[10] ;  // ДАТА СОЗДАНИЯ ФАЙЛА (ДД/ММ/ГГ\0)
char        Nomenclature[24] ; //24 // НОМЕНКЛАТУРА ЛИСТА (ASCIIZ)
int   Scale            ;  // МАСШТАБ ЛИСТА (ЗНАМЕНАТЕЛЬ)
char        SheetName[26]    ;  // УСЛОВНОЕ НАЗВАНИЕ ЛИСТА (ASCIIZ)

                                       // ИНФОРМАЦИОННЫЕ ФЛАЖКИ
unsigned short int  StateFlag      :2; // Флаг состояния данных
unsigned short int  ProjectionFlag :1; // Флаг соответсвия проекции
unsigned short int  CoordinateFlag :2; // Флаг наличия реальных координат
unsigned short int  MethodFlag     :2; // Флаг метода кодирования
unsigned short int  Placeholder1   :1; // Резерв = 0
unsigned short int  FrameFlag      :8; // Признак сводки по рамке
unsigned short int  Placeholder2     ; // Резерв = 0

                                     // НОМЕР КЛАССИФИКАТОРА
short int   ObjectsClassificator   ; // Классификатор объектов
short int   SemanticClassificator  ; // Классификатор семантики

unsigned char        Mask[8]  ;  // МАСКА НАЛИЧИЯ ЭЛЕМЕНТОВ СОДЕРЖАНИЯ

         // ПРЯМОУГОЛЬНЫЕ КООРДИНАТЫ УГЛОВ ЛИСТА (в дециментрах)

int   XSouthWestCoordinate  ; // X юго-западного угла (вертикаль)
int   YSouthWestCoordinate  ; // Y юго-западного угла (горизонталь)
int   XNorthWestCoordinate  ; // X северо-западного угла 
int   YNorthWestCoordinate  ; // Y северо-западного угла
int   XNorthEastCoordinate  ; // X северо-восточного угла
int   YNorthEastCoordinate  ; // Y северо-восточного угла
int   XSouthEastCoordinate  ; // X юго-восточного угла
int   YSouthEastCoordinate  ; // Y юго-восточного угла

         // ГЕОДЕЗИЧЕСКИЕ КООРДИНАТЫ УГЛОВ ЛИСТА
         // (умноженные на 100 000 000 в радианах )
int   BSouthWestCoordinate   ; // B юго-западного угла
int   LSouthWestCoordinate   ; // L юго-западного угла
int   BNorthWestCoordinate   ; // B северо-западного угла
int   LNorthWestCoordinate   ; // L северо-западного угла
int   BNorthEastCoordinate   ; // B северо-восточного угла
int   LNorthEastCoordinate   ; // L северо-восточного угла
int   BSouthEastCoordinate   ; // B юго-восточного угла
int   LSouthEastCoordinate   ; // L юго-восточного угла

          // МАТЕМАТИЧЕСКАЯ ОСНОВА ЛИСТА

unsigned char EllipsoideKind       ; // Вид эллипсоида
unsigned char HeightSystem         ; // Система высот
unsigned char MaterialProjection   ; // Проекция исх. материала
unsigned char CoordinateSystem     ; // Система координат
unsigned char PlaneUnit            ; // Единица измерения в плане
unsigned char HeightUnit           ; // Единица измерения по высоте
unsigned char FrameKind            ; // Вид рамки                      // версия >= 230   до того резерв
unsigned char MapType              ; // Обобщенный тип карты           // версия >= 230   до того резерв

          // СПРАВОЧНЫЕ ДАННЫЕ ПО ИСХОДНОМУ МАТЕРИАЛУ

char           Date[10]            ; // Дата съемки местности(ДД/ММ/ГГ\0)
unsigned char  MaterialKind        ; // Вид исходного материала
unsigned char  MaterialType        ; // Тип исходного материала
int       MagneticAngle       ; // Магнитное склонение
int       MeridianAngle       ; // Среднее сближение меридианов
                                     // (х 100 000 000 в радианах)

          // СПРАВОЧНЫЕ ДАННЫЕ ПО ВЫСОТАМ (в дециметрах)

short int      ReliefHeight        ; // Высота сечения рельефа 
int       MaxReliefHeight     ; // Максимальная высота рельефа
int       MinReliefHeight     ; // Минимальная высота рельефа
int       MaxHorizonHeight    ; // Максимальная высота горизонтали
int       MinHorizonHeight    ; // Минимальная высота горизонтали

          // СПРАВОЧНЫЕ ДАННЫЕ ПО РАМКЕ (в десятых долях миллиметра)

unsigned short int NorthSideFrameSize; // Размеры северной стороны
unsigned short int SouthSideFrameSize; // Размеры южной стороны      
unsigned short int SideviewFrameSize; // Размеры боковой стороны  
unsigned short int DiagonalFrameSize ; // Размеры диагонали

          // ХАРАКТЕРИСТИКИ ПРИБОРА (точек/дискрет  на метр)
                                                                                       // версия 220 short DeviceCapability (точки на сантиметр)
int    DeviceCapability         ; // Разрешающая способность прибора (точки на метр)   //            short ? Step
                                                                                       // версия >=220
          // РАСПОЛОЖЕНИЕ РАМКИ НА ПРИБОРЕ
          // (в системе прибора в дискретах)

int   XSouthWestLocation     ; // X юго-западного угла  (вертикаль)
int   YSouthWestLocation     ; // Y юго-западного угла (горизонталь)
int   XNorthWestLocation     ; // X северо-западного угла
int   YNorthWestLocation     ; // Y северо-западного угла
int   XNorthEastLocation     ; // X северо-восточного угла
int   YNorthEastLocation     ; // Y северо-восточного угла
int   XSouthEastLocation     ; // X юго-восточного угла   
int   YSouthEastLocation     ; // Y юго-восточного угла

          // КЛАССИФИКАЦИОННЫЙ КОД РАМКИ ОБЪЕКТА

int   ClassificationCodeFrame; // Из классификатора объектов

         // СПРАВОЧНЫЕ ДАННЫЕ ПО ПРОЕКЦИИ ИСХОДНОГО МАТЕРИАЛА
         // (умноженные на 100 000 000 в радианах )

int   FirstMainParallel      ; // Первая главная параллель        // версия >=231
int   SecondMainParallel     ; // Вторая главная параллель        // версия >=231
int   AxisMeridian           ; // Осевой меридиан                 // версия >=231
int   MainPointParallel      ; // Параллель главной точки         // версия >=231
int   Placeholder3           ; // Резерв = 0                      // версия >=231

          } SXFPASP3;
#pragma pack(pop)


        //  ДЕСКРИПТОР ДАННЫХ ФАЙЛА ФОРМАТА  "SXF3"

#pragma pack(push, 1)
typedef struct {

int   DataLabel         ; // Идентификатор данных (0x00544144 (DAT))
int   DescriptorLength  ; // Длина дескриптора
char        Nomenclature[24]  ; // Номенклатура листа (ASCIIZ)
int   DataRecordAmount  ; // Число записей данных

                                        // ИНФОРМАЦИОННЫЕ ФЛАЖКИ
unsigned short int  StateFlag      :2; // Флаг состояния данных
unsigned short int  ProjectionFlag :1; // Флаг соответствия проекции
unsigned short int  CoordinateFlag :2; // Флаг наличия реальных координат   // версия >=231
unsigned short int  MethodFlag     :2; // Флаг метода кодирования
unsigned short int  GeneralTable   :1; // Таблица генерализации
unsigned short int  FrameFlag      :8; // Признак сводки по рамке
unsigned short int  Placeholder2     ; // Резерв = 0

                                     // НОМЕР КЛАССИФИКАТОРА
short int   ObjectsClassificator   ; // Классификатор объектов
short int   SemanticClassificator  ; // Классификатор семантики

               } DESCRIPTOR3;
#pragma pack(pop)

        //  ЗАГОЛОВОК ЗАПИСИ ФАЙЛА ФОРМАТА  "SX3"

//#pragma pack(push, 1)
typedef  struct {

int   RecordLabel   ;  // ИДЕНТИФИКАТОР НАЧАЛА ЗАПИСИ (0x7FFF7FFF)
int   RecordLength  ;  // ОБЩАЯ ДЛИНА ЗАПИСИ (с заголовком)
int   MetricLength  ;  // ДЛИНА МЕТРИКИ В БАЙТАХ

unsigned int  ClassificalCode       ; // КЛАССИФИКАЦИОННЫЙ КОД

                                            // СОБСТВЕННЫЙ НОМЕР ОБЪЕКТА
//unsigned short int  MemberNumber          ; // Младшая часть
//unsigned short int  UnionNumber           ; // Старшая часть
unsigned short int  ObjectNumber          ;

                                            // СПРАВОЧНЫЕ ДАННЫЕ
unsigned short int  Local              : 2; // Характер локализации
unsigned short int  Direct             : 2; // Направление цифрования
unsigned short int  Limit              : 4; // Выход на рамки
unsigned short int  Abridge            : 1; // Признак замкнутости
unsigned short int  SemanticOccurrence : 1; // Наличие семантики
unsigned short int  MetricElementSize  : 1; // Размер элемента метрики
unsigned short int  GroupFlag          : 1; // Признак группового объекта
unsigned short int  Reserve1           : 4; // Резерв
unsigned short int  MetricRecordFormat : 1; // Формат записи метрики
unsigned short int  NotationDimension  : 1; // Размерность представления
unsigned short int  MetricElementType  : 1; // Тип элемента метрики
unsigned short int  OrientObjectFlag   : 2; // Признак векторного объекта
unsigned short int  MetricWithTextFlag : 1; // Признак метрики с текстом  // версия >=300 ?
unsigned short int  Reserve2           : 2; // Резерв

                                            // УРОВЕНЬ ГЕНЕРАЛИЗАЦИИ
unsigned short int   Bot               : 4; // Нижняя граница видимости
unsigned short int   Top               : 4; // Верхняя граница видимости

                                            // ОПИСАТЕЛЬ ГРУППЫ
int            GroupNumber          ; // Номер группы                           // версия >= 230 до того описатель подписи

                                            // ОПИСАТЕЛЬ МЕТРИКИ
short int            SubObjectNumber      ; // Число подобъектов
unsigned short int   PointMetricNumber    ; // Число точек метрики
                } SXFHEAD3;
//#pragma pack(pop)

#endif //SXF3_H_INCLUDED
