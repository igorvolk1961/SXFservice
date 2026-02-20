#ifndef MAP_HEAD_H
#define MAP_HEAD_H

class MapHead{
public:
    unsigned long int mapLabel;         // 1	Идентификатор записи	0	4 	0x7F7F7F7F
    unsigned long int length;           // 2	Длина записи	4	4 	0x0350
    unsigned long int structureVersion; // 3	Версия структуры	8	4 	0x00000700
    unsigned long int dataVersion;      // 4	Версия данных	12	4 	0x00414E
    unsigned long int sheetCount;        // 5	Число листов	16	4
    unsigned long int editCounter;      // 6	Счетчик редактирования	20	4
    unsigned char scaleTableKind;       // 7	Таблица масштабов	24	1 0 – мелкомасштабная, 1 – крупномасштабная.
    unsigned char encoding;             // 8	Кодировка символов	25	1	(0 - АNSI, 1 - KOI8)
    unsigned char sortFlag;             // 9	Признак сортировки	26	1	0 – даные не отсортированы
    unsigned char doublPrecFlag;        // 10	Признак двойной точности координат	27	1		1 – двойная точность
    unsigned long int reserv0;          // 11	� езерв	28	4		� авно 0
    double originX;                     // 12	Начало координат по оси X	32  8	В метрах
    double originY;                     // 13	Начало координат по оси Y	40	8	В  метрах
    double mniX;                        // 14	Минимум габаритов района по X	48	8		В  метрах
    double minY;                        // 15	Минимум габаритов района по Y	56	8		В  метрах
    double maxX;                        // 16	Максимум габаритов района по X	64	8		В  метрах
    double maxY;                        // 17	Минимум габаритов района по Y	72	8		В  метрах
    long metadataLength;                // 18   Длина записи метаданных	80	4		0xD0
    char name[32];                      // 19	Имя района	84	32
    long scaleDenominator;              // 20	Знаменатель масштаба	116	4
    long projectionFlag;                // 21	Флаг соответствия проекции	120	4		Примечание 1.
    long ellipsoideKind;                // 22	Вид эллипсоида	124	4		Примечание 2.
    long heightSystem;                  // 23	Система высот	128	4		Примечание 3.
    long materialProjection;            // 24	Проекция исходного материала	132	4		Примечание 4.
    long coordinateSystem;              // 25	Система координат	136	4		Примечание 5.
    long planeUnit;                     // 26	Единица измерения в плане	140	4		Примечание 6.
    long heightUnit;                    // 27	Единица измерения по высоте	144	4		Примечание 6.
    long frameKind;                     // 28	Вид рамки	148	4		Примечание 7.
    long mapType;                       // 29	Обобщенный тип карты	152	4		Примечание 8.
    long deviceCapability;              // 30	� азрешающая способность прибора	156	4
    long projectionState;               // 31	Наличие данных о проекции	160	4
    long sheetOrder;                     // 32	Порядок отображения листов	164	4		0 – произвольный, 1 – по порядку
    long coordinateFlag;                // 33	Признак реальных координат	168	4		0 – в дискретах, 1 – в метрах на местности
    long zone;                          // 34	Номер зоны	172	4		Заполняется системой при запросе формуляра - номер зоны топокарты
    double firstMainParallel;           // 35	Первая главная параллель	176	8		В радианах
    double secondMainParallel;          // 36	Вторая главная параллель	184	8		В радианах
    double axisMeridian;                // 37	Осевой меридиан	192	8		В радианах
    double mainPointParallel;           // 38	Параллель главной точки	200	8		В радианах
    double poleLatitude;                // 39	Широта полюса проекции	208	8		В радианах
    double poleLongitude;               // 40	Долгота полюса проекции	216	8		В радианах
    double reserv1;                     // 41	� езерв	224	64		� авно 0
    char rscFileName[260];              // 42	Имя файла-классификатора (RSC)	288	260
    unsigned long int rscEditCounter;   // 43	Счетчик редактирования RSC	548	4
    char gdxFileName[260];              // 44	Имя файла GDX	552	260		Устаревшее
    unsigned long int gdxFlag;          // 45   Признак работы с GDX	812	4		Устаревшее
    unsigned long int objectCodeShift;  // 46	Смещение на резервную таблицу кодов объектов	816	4
    unsigned long int objectCodeName;   // 47	Длина таблицы 	820	4
    unsigned long int reserv2;          // 48	� езерв	824	24		� авно 0
};

#endif // MAP_HEAD_H
