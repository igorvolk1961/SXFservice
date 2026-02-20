#include "heightmatrixbuilder.h"
#include "mapacces.h"
#include "global.h"
#include "sxfutils.h"
#include "hmaprecord.h"
#include "myexception.h"

void HeightMatrixBuilder::mapToMtw(const QByteArray &baseFilePath,
                                   const QByteArray &filterFilePath,
                                   const QByteArray &mtwPath,
                                   BUILDMTW* mtwparm,
                                   long int &epsg){
    HmapRecord* hmapRecord = NULL;
    HMAP hmap = 0;
    pthread_mutex_init(&g_mutex_filePath_hmap, NULL);
    if (g_filePath_hmap_map.contains(baseFilePath)){
        hmapRecord = g_filePath_hmap_map[baseFilePath];
        hmap = hmapRecord->getHmap();
    }
    pthread_mutex_destroy(&g_mutex_filePath_hmap);
    if (hmapRecord == NULL) {
        if (!QFile::exists(baseFilePath)) return;
        hmap = map->OpenData(qPrintable(baseFilePath), GENERIC_READ);
        if (hmap == 0){
            throw new MyException(QString("Ошибка при открытии файла %1").arg(QString(baseFilePath)));
        }
        hmapRecord = new HmapRecord(hmap);
        pthread_mutex_init(&g_mutex_filePath_hmap, NULL);
        g_filePath_hmap_map[baseFilePath] = hmapRecord;
        pthread_mutex_destroy(&g_mutex_filePath_hmap);
    }

    while (true) {
        g_mutex_hmap.lock();
        if (g_buisyHmaps.contains(hmap)){
          g_hmapIsNotBuisy.wait(&g_mutex_hmap);
        } else {
            g_buisyHmaps.insert(hmap);
            g_mutex_hmap.unlock();
            break;
        }
        g_mutex_hmap.unlock();
    }

    bool hmapStilExists;
    pthread_mutex_init(&g_mutex_filePath_hmap, NULL);  // Повторная проверка на случай, если пока ожидали доступа, кто-то закрыл hmap
    hmapStilExists = g_filePath_hmap_map.contains(baseFilePath);
    pthread_mutex_destroy(&g_mutex_filePath_hmap);
    if (!hmapStilExists) {
        if (!QFile::exists(baseFilePath)) return;
        hmap = map->OpenData(qPrintable(baseFilePath), GENERIC_READ); // hmap закрыт по таймеру - откроем заново
        if (hmap == 0){
            throw new MyException(QString("Ошибка при открытии файла %1").arg(QString(baseFilePath)));
        }
        hmapRecord = new HmapRecord(hmap);
        pthread_mutex_init(&g_mutex_filePath_hmap, NULL);
        g_filePath_hmap_map[baseFilePath] = hmapRecord;
        pthread_mutex_destroy(&g_mutex_filePath_hmap);
    }

/**************************************************/
    MAPREGISTEREX mapreg;
    LISTREGISTER listreg;
    mapGetMapInfoEx(hmap, 1, &mapreg, &listreg);
    epsg = calcEPSG(&mapreg);

    if ((mtwparm->Width == 0) ||
        (mtwparm->Height == 0)){
        mtwparm->BeginX = mapGetMapX1(hmap);
        mtwparm->BeginY = mapGetMapY1(hmap);
        double x2 = mapGetMapX2(hmap);
        double y2 = mapGetMapY2(hmap);
        mtwparm->Width = y2 - mtwparm->BeginY;
        mtwparm->Height = x2 - mtwparm->BeginX;
    }

    const char* filtername = filterFilePath.constData();
    const char* mtwname = mtwPath.constData();

    /*
        Построение матрицы по векторной карте на заданный участок района работ.
        \param hMap       Исходная карта для построения матрицы;
        \param mtrname    Полное имя создаваемой матрицы;
        \param filtername Полное имя фильтра объектов.
                          Если filtername равно нулю - фильтр объектов
                          не используется;
        \param mtrparm    Параметры создаваемой матрицы;
        \param handle     Идентификатор окна диалога, которому посылаются
                          сообщения о ходе процесса:
                          Если handle равно нулю - сообщения не посылаются.
        Вместе с картой может располагаться фильтр объектов - текстовый файл
        MTRCREA.IMH, содержащий перечень кодов объектов, используемых при
        построении матрицы (см. MAPAPI.DOC).
        При ошибке возвращает ноль.
    */
    long int result = mapBuildMtw(hmap, mtwname, filtername, mtwparm, 0);
    /**************************************************/

    g_mutex_hmap.lock();
    g_buisyHmaps.remove(hmap);
    g_hmapIsNotBuisy.wakeOne();
    g_mutex_hmap.unlock();

    if (result == 0){
           throw ("Error in mapBuildMtw");
    }
}

