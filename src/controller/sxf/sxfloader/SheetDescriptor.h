#ifndef SHEETDESCRIPTOR_H
#define SHEETDESCRIPTOR_H

class SheetDescriptor{
public:
unsigned long int sheetLabel;            // 1	Идентификатор записи	0	4		0x7F7F7F7F
unsigned long int DataRecordAmount;     // 2	Число объектов	4	4
unsigned long int sheetNumber;           // 3	Номер листа в карте	8	4
unsigned long int ClassificationCodeFrame; //  4	Номер объекта-рамки листа	12	4
double minX;                            // 5	Минимум габаритов листа по X	16	8		В метрах
double minY;                            // 6	Минимум габаритов листа по Y	24	8		В метрах
double maxX;                            // 7	Максимум габаритов листа по X	32	8		В метрах
double maxY;                            // 8	Максимум габаритов листа по Y	40	8		В метрах
char reserv0[32];                        // 9	Резерв	48	32		Используется при открытии карты для размещения временных данных
double originX;                         // 10	Точка отсчета для отображения листа по оси X	80	8		В метрах
double originY;                         // 11	Точка отсчета для отображения листа по оси Y	88	8		В метрах
long metadataLength;                    // 12	Длина записи метаданных	96	4		0x0220
char nomenclature[32];                  // 13	Номенклатура листа 	100	32
char sheetName[32];                     // 14	Название листа   132	32
char commonNamePart[260];               // 15	Общая часть имени файлов данных 	164	260
double xSouthWestCoordinate;            // 16   X юго-западного угла (вертикаль)
double ySouthWestCoordinate;            // 17   Y юго-западного угла (горизонталь)
double xNorthWestCoordinate;            // 18   X северо-западного угла
double yNorthWestCoordinate;            // 19   Y северо-западного угла
double xNorthEastCoordinate;            // 20   X северо-восточного угла
double yNorthEastCoordinate;            // 21   Y северо-восточного угла
double xSouthEastCoordinate;            // 22   X юго-восточного угла
double ySouthEastCoordinate;            // 23   Y юго-восточного угла
double bSouthWestCoordinate;            // 24   B юго-западного угла
double lSouthWestCoordinate;            // 25   L юго-западного угла
double bNorthWestCoordinate;            // 26   B северо-западного угла
double lNorthWestCoordinate;            // 27   L северо-западного угла
double bNorthEastCoordinate;            // 28   B северо-восточного угла
double lNorthEastCoordinate;            // 29   L северо-восточного угла
double bSouthEastCoordinate;            // 30   B юго-восточного угла
double lSouthEastCoordinate;            // 31   L юго-восточного угла
long materialKind;                      // 32	Вид исходного материала	552	4		Примечание 1.
long materialType;                      // 33	Тип исходного материала	556	4		Примечание 2.
long reliefHeight;                      // 34	Высота сечения рельефа	560	4		В метрах
char date[12];                          // 35	Дата съемки	564	12		"ГГГГММДД"
double magneticAngle;                   // 36	Магнитное склонение	576	8		В радианах
double magneticAngleChange;             // 37	Годовое магнитное склонение	584	8		В радианах
double meridianAngle;                   // 38	Среднее сближение меридианов	592	8		В радианах
char magneticMeasureDate[12];           // 39	Дата склонения	600	12		"ГГГГММДД"
char reserv1[28];                       // 40	Резерв    	612	28		Равно 0
char creationDate[12];                  // 41	Дата создания листа	640	12		"ГГГГММДД"
unsigned long int reserv2;              // 42	Резерв	652	4		Равно 0
char hdrFileName[264];                  // 43	Имя файла HDR	656	264
char datFileName[264];                  // 44	Имя файла DАT	920	264
char semFileName[264];                  // 45	Имя файла SEM	1184	264
char drwFileName[264];                  // 46	Имя файла DRW	1448	264
unsigned char sortFlag;                 // 47	Признак сортировки листа	1712	1		0 – данные не отсортированы
unsigned char reserv3[15];                  // 48	Резерв	1713	15		Равно 0
};

#endif // SHEETDESCRIPTOR_H
