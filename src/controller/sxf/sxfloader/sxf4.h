#ifndef SXF4_H_INCLUDED
#define SXF4_H_INCLUDED

        //  ПАСПО� Т ФАЙЛА ФО� МАТА  "SXF4"


#pragma pack(push, 1)
typedef  struct {
                                // ИДЕНТИФИКАТО�  ФАЙЛА
int   SxfLabel         ;  // 0x00465853 (SXF)
int   PassportLength   ;  // ДЛИНА ПАСПО� ТА В БАЙТАХ
int    Edition ;   // 0x00040000
int   CheckSum;  // КОНТ� ОЛЬНАЯ СУММА ФАЙЛА
char        CreationDate[12] ;  // ДАТА СОЗДАНИЯ ФАЙЛА (ДД/ММ/ГГ\0)
char        Nomenclature[32] ;  // НОМЕНКЛАТУ� А ЛИСТА (ASCIIZ)
int   Scale            ;  // МАСШТАБ ЛИСТА (ЗНАМЕНАТЕЛЬ)
char        SheetName[32]    ;  // УСЛОВНОЕ НАЗВАНИЕ ЛИСТА (ASCIIZ)

                                       // ИНФО� МАЦИОННЫЕ ФЛАЖКИ
unsigned short int  StateFlag      :2; // Флаг состояния данных
unsigned short int  ProjectionFlag :1; // Флаг соответсвия проекции
unsigned short int  CoordinateFlag :2; // Флаг наличия реальных координат
unsigned short int  MethodFlag     :2; // Флаг метода кодирования
unsigned short int  GeneralTable   :1; // Таблица генерализации
unsigned short int  EncodingFlag   :8; // Флаг кодировки подписи
unsigned short int  Placeholder2     ; // � езерв = 0

                                     // НОМЕ�  КЛАССИФИКАТО� А
short int   ObjectsClassificator   ; // Классификатор объектов
short int   SemanticClassificator  ; // Классификатор семантики

         // П� ЯМОУГОЛЬНЫЕ КОО� ДИНАТЫ УГЛОВ ЛИСТА (в метрах)

double   XSouthWestCoordinate  ; // X юго-западного угла (вертикаль)
double   YSouthWestCoordinate  ; // Y юго-западного угла (горизонталь)
double   XNorthWestCoordinate  ; // X северо-западного угла
double   YNorthWestCoordinate  ; // Y северо-западного угла
double   XNorthEastCoordinate  ; // X северо-восточного угла
double   YNorthEastCoordinate  ; // Y северо-восточного угла
double   XSouthEastCoordinate  ; // X юго-восточного угла
double   YSouthEastCoordinate  ; // Y юго-восточного угла

         // ГЕОДЕЗИЧЕСКИЕ КОО� ДИНАТЫ УГЛОВ ЛИСТА (в радианах )
double   BSouthWestCoordinate   ; // B юго-западного угла
double   LSouthWestCoordinate   ; // L юго-западного угла
double   BNorthWestCoordinate   ; // B северо-западного угла
double   LNorthWestCoordinate   ; // L северо-западного угла
double   BNorthEastCoordinate   ; // B северо-восточного угла
double   LNorthEastCoordinate   ; // L северо-восточного угла
double   BSouthEastCoordinate   ; // B юго-восточного угла
double   LSouthEastCoordinate   ; // L юго-восточного угла

          // МАТЕМАТИЧЕСКАЯ ОСНОВА ЛИСТА

unsigned char EllipsoideKind       ; // Вид эллипсоида
unsigned char HeightSystem         ; // Система высот
unsigned char MaterialProjection   ; // Проекция исх. материала
unsigned char CoordinateSystem     ; // Система координат
unsigned char PlaneUnit            ; // Единица измерения в плане
unsigned char HeightUnit           ; // Единица измерения по высоте
unsigned char FrameKind            ; // Вид рамки
unsigned char MapType              ; // Обобщенный тип карты

          // СП� АВОЧНЫЕ ДАННЫЕ ПО ИСХОДНОМУ МАТЕ� ИАЛУ

char           Date[12]            ; // Дата съемки местности(ДД/ММ/ГГ\0)
unsigned char  MaterialKind        ; // Вид исходного материала
unsigned char  MaterialType        ; // Тип исходного материала
unsigned short int  Placeholder3   ; // � езерв = 0
double         MagneticAngle       ; // Магнитное склонение
double         MeridianAngle       ; // Среднее сближение меридианов (в радианах)
double         MagneticAngleChange ; // Годовое изменение магнитного склонения
char           MagneticMeasureDate[12]; // Дата измерения склонения
int       Placeholder4        ; // � езерв = 0

          // СП� АВОЧНЫЕ ДАННЫЕ ПО ВЫСОТАМ (в дециметрах)

double         ReliefHeight        ; // Высота сечения рельефа
int       Placeholder5        ; // � езерв = 0
int       Placeholder6        ; // � езерв = 0

          // ХА� АКТЕ� ИСТИКИ П� ИБО� А (точек/дискрет  на метр)

int    DeviceCapability         ; // � азрешающая способность прибора

          // � АСПОЛОЖЕНИЕ � АМКИ НА П� ИБО� Е
          // (в системе прибора в дискретах)

int   XSouthWestLocation     ; // X юго-западного угла  (вертикаль)
int   YSouthWestLocation     ; // Y юго-западного угла (горизонталь)
int   XNorthWestLocation     ; // X северо-западного угла
int   YNorthWestLocation     ; // Y северо-западного угла
int   XNorthEastLocation     ; // X северо-восточного угла
int   YNorthEastLocation     ; // Y северо-восточного угла
int   XSouthEastLocation     ; // X юго-восточного угла   
int   YSouthEastLocation     ; // Y юго-восточного угла

          // КЛАССИФИКАЦИОННЫЙ КОД � АМКИ ОБЪЕКТА

int   ClassificationCodeFrame; // Из классификатора объектов

         // СП� АВОЧНЫЕ ДАННЫЕ ПО П� ОЕКЦИИ ИСХОДНОГО МАТЕ� ИАЛА
         // (умноженные на 100 000 000 в радианах )

double   FirstMainParallel      ; // Первая главная параллель
double   SecondMainParallel     ; // Вторая главная параллель
double   AxisMeridian           ; // Осевой меридиан
double   MainPointParallel      ; // Параллель главной точки
double   PoleLatitude           ; // Широта полюса
double   PoleLongitude          ; // Долгота полюса

          } SXFPASP4;
#pragma pack(pop)


        //  ДЕСК� ИПТО�  ДАННЫХ ФАЙЛА ФО� МАТА  "SXF4"

#pragma pack(push, 1)
typedef struct {

int   DataLabel         ; // Идентификатор данных (0x00544144 (DAT))
int   DescriptorLength  ; // Длина дескриптора
char        Nomenclature[32]  ; // Номенклатура листа (ASCIIZ)
int   DataRecordAmount  ; // Число записей данных

                                        // ИНФО� МАЦИОННЫЕ ФЛАЖКИ
unsigned short int  StateFlag      :2; // Флаг состояния данных
unsigned short int  ProjectionFlag :1; // Флаг соответствия проекции
unsigned short int  CoordinateFlag :2; // Флаг наличия реальных координат
unsigned short int  MethodFlag     :2; // Флаг метода кодирования
unsigned short int  GeneralTable   :1; // Таблица генерализации
unsigned short int  EncodingFlag   :8; // Флаг кодировки подписи
unsigned short int  Placeholder2     ; // � езерв = 0

                                     // НОМЕ�  КЛАССИФИКАТО� А
short int   ObjectsClassificator   ; // Классификатор объектов
short int   SemanticClassificator  ; // Классификатор семантики

               } DESCRIPTOR4;
#pragma pack(pop)

        //  ЗАГОЛОВОК ЗАПИСИ ФАЙЛА ФО� МАТА  "SXF4"

//#pragma pack(push, 1)
typedef  struct {

int   RecordLabel   ;  // ИДЕНТИФИКАТО�  НАЧАЛА ЗАПИСИ (0x7FFF7FFF)
int   RecordLength  ;  // ОБЩАЯ ДЛИНА ЗАПИСИ (с заголовком)
int   MetricLength  ;  // ДЛИНА МЕТ� ИКИ В БАЙТАХ

unsigned int  ClassificalCode       ; // КЛАССИФИКАЦИОННЫЙ КОД

                                            // СОБСТВЕННЫЙ НОМЕ�  ОБЪЕКТА
//unsigned short int  MemberNumber          ; // Младшая часть
//unsigned short int  UnionNumber           ; // Старшая часть
unsigned int  ObjectNumber          ;

                                            // СП� АВОЧНЫЕ ДАННЫЕ
unsigned short int  Local              : 4; // Характер локализации
unsigned short int  Limit              : 4; // Выход на рамки
unsigned short int  Abridge            : 1; // Признак замкнутости
unsigned short int  SemanticOccurrence : 1; // Наличие семантики
unsigned short int  MetricElementSize  : 1; // � азмер элемента метрики
unsigned short int  Reserve0           : 1; // � езерв
unsigned short int  Reserve1           : 4; // � езерв
unsigned short int  MetricRecordFormat : 1; // Формат записи метрики
unsigned short int  NotationDimension  : 1; // � азмерность представления
unsigned short int  MetricElementType  : 1; // Тип элемента метрики
unsigned short int  MetricWithTextFlag : 1; // Признак метрики с текстом
unsigned short int  OrientObjectFlag   : 1; // Признак векторного объекта
unsigned short int  ScaledFlag         : 1; // Масштабируемость графики
unsigned short int  SplineFlag         : 2; // Признак построения сплайна по метрике

                                            // У� ОВЕНЬ ГЕНЕ� АЛИЗАЦИИ
unsigned short int   Bot               : 4; // Нижняя граница видимости
unsigned short int   Top               : 4; // Верхняя граница видимости

int            PointMetricNumber1;    // Число точек метpики для  больших объектов

                                            // ОПИСАТЕЛЬ МЕТ� ИКИ
short int            SubObjectNumber      ; // Число подобъектов
unsigned short int   PointMetricNumber    ; // Число точек метрики

                } SXFHEAD4;
//#pragma pack(pop)

#endif //SXF4_H_INCLUDED
