#include "wms_getmap_opertaion.h"
#include <math.h>
#include <sys/types.h>
#include <unistd.h>
#include "sxfutils.h"
#include "global.h"
#include "hmaprecord.h"
#include "myexception.h"
#include <QCoreApplication>
#include <QHash>
#include <QFileInfo>
#include "try.h"


pthread_mutex_t mutex_hmap;

void restart_server();

WMSGetMapOperation::WMSGetMapOperation(int projCode,
                                       double minX, double minY, double maxX, double maxY,
                                       int width, int height,
                                       QByteArray &format){

    this->projCode = projCode;
    this->minX = minX;
    this->minY = minY;
    this->maxX = maxX;
    this->maxY = maxY;
    this->width = width;
    this->height = height;
    this->format = format;

    pixelWidthMM = 25.4 / 81;
    pixelHeightMM = 25.4 / 80;
}

void WMSGetMapOperation::process(const QByteArray &filePath, QImage &image){
    HmapRecord* hmapRecord = NULL;
    HMAP hmap = 0;
    pthread_mutex_init(&g_mutex_filePath_hmap, NULL);
    if (g_filePath_hmap_map.contains(filePath)){
        hmapRecord = g_filePath_hmap_map[filePath];
        hmap = hmapRecord->getHmap();
    }
    if (hmapRecord == NULL) {
        if (!QFile::exists(filePath)) return;
        hmap = map->OpenData(qPrintable(filePath), GENERIC_READ);
        if (hmap == 0){
            throw new MyException(QString("Ошибка при открытии файла %1").arg(QString(filePath)));
        }
        hmapRecord = new HmapRecord(hmap);
        g_filePath_hmap_map[filePath] = hmapRecord;
    }
    pthread_mutex_destroy(&g_mutex_filePath_hmap);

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
    hmapStilExists = g_filePath_hmap_map.contains(filePath);
    pthread_mutex_destroy(&g_mutex_filePath_hmap);
    if (!hmapStilExists) {
        if (!QFile::exists(filePath)) return;
        hmap = map->OpenData(qPrintable(filePath), GENERIC_READ); // hmap закрыт по таймеру - откроем заново
        if (hmap == 0){
            throw new MyException(QString("Ошибка при открытии файла %1").arg(QString(filePath)));
        }
        hmapRecord = new HmapRecord(hmap);
        pthread_mutex_init(&g_mutex_filePath_hmap, NULL);
        g_filePath_hmap_map[filePath] = hmapRecord;
        pthread_mutex_destroy(&g_mutex_filePath_hmap);
    }

//    char text[256];
//    sprintf(text, "hmap=%lld\n", hmap);
//    trace(text);

/**************************************************/
    g_mutex_draw_map.lock();
/**************************************************/

    // Запросить ширину пиксела изображения карты в метрах на местности
     // для текущего масштаба изображения
    double pixelWidth_meter = map->GetPixelWidth(hmap);

     // Запросить высоту пиксела изображения карты в метрах на местности
     // для текущего масштаба изображения
    double pixelHeight_meter = map->GetPixelHeight(hmap);

    double realShowScale =  map->GetRealShowScale(hmap);

    pixelWidthMM = pixelWidth_meter * 1000. / realShowScale;
    pixelHeightMM = pixelHeight_meter * 1000. / realShowScale;

    long int offset_x;
    long int offset_y;
    setMapView(hmap, 0, offset_x, offset_y);
    XIMAGEDESC xi;
    mapPaintToX(hmap, offset_x, offset_y, xi);
    COLORREF backColor = map->GetBackColor(hmap);


/**************************************************/
    g_mutex_draw_map.unlock();
/**************************************************/

    g_mutex_hmap.lock();
    g_buisyHmaps.remove(hmap);
    g_hmapIsNotBuisy.wakeOne();
    g_mutex_hmap.unlock();

    xImageDescToImage(image, xi, backColor);
    delete xi.Point;

}

void WMSGetMapOperation::setMapView(HMAP hmap, int gutter,
        long int &offset_x, long int &offset_y) {
//    ___try
    {
        double xx0;
        double yy0;
        double xx1;
        double yy1;
        // найдем центральную точку

        if (projCode) { // не градусы, значит метры
            xx0 = minY;
            yy0 = minX;
            xx1 = maxY;
            yy1 = maxX;
        } else {
            xx0 = minY * M_PI / 180.;
            yy0 = minX * M_PI / 180.;
            xx1 = maxY * M_PI / 180.;
            yy1 = maxX * M_PI / 180.;

            map->GeoToPlane(hmap, &xx0, &yy0);
            map->GeoToPlane(hmap, &xx1, &yy1);
        }

        double xx = 0.5 * (xx0 + xx1);
        double yy = 0.5 * (yy0 + yy1);

        double dx_meter = qAbs(xx1 - xx0);
        double dy_meter = qAbs(yy1 - yy0);

        int winWidth_pix = width;
        int winHeight_pix = height;

        // рассчитаем масштаб

        double widthMM = winWidth_pix * pixelWidthMM;
        double heightMM = winHeight_pix * pixelHeightMM;
        double scaleX = dx_meter * 1000. / heightMM;
        double scaleY = dy_meter * 1000. / widthMM;
        double scale = qMax(scaleX, scaleY);

        // установим на карте требуемый масштаб и центральную точку
        double x = xx;
        double y = yy;

        map->PlaneToPicture(hmap, &x, &y);

        long int x_pix = (long int) x;
        long int y_pix = (long int) y;

//        printf("m_map->SetViewScale 1 x_pix=%0.0f y_pix=%0.0f scale=%0.0f\n", x, y, scale);
        map->SetViewScale(hmap, &x_pix, &y_pix, scale);
//        printf("m_map->SetViewScale after 1\n");

        x = xx;
        y = yy;

        map->PlaneToPicture(hmap, &x, &y);
        x_pix = qRound(x);
        y_pix = qRound(y);

//        printf("m_map->SetViewScale 2 x_pix=%0.0f y_pix=%0.0f scale=%0.0f\n", x, y, scale);
        map->SetViewScale(hmap, &x_pix, &y_pix, scale); // еще раз для точности
//        printf("m_map->SetViewScale after 2\n");
        // найдем смещение отображаемой области карты
        winWidth_pix += 2 * gutter;
        winHeight_pix += 2 * gutter;
        offset_x = x_pix - winWidth_pix / 2;
        offset_y = y_pix - winHeight_pix / 2;
    }
//    ___except
    if (false)
    {
        QString message = QString("\nERROR in setMapView hmap=%1\n"
                                  "server restarted").arg(hmap);
        printf("%s\n", qPrintable(message));
        qFatal(qPrintable(message));
        restart_server();
        exit(1);
    }
//    ___end_try
}

void WMSGetMapOperation::mapPaintToX(HMAP hmap, int offset_x, int offset_y,
        XIMAGEDESC &xi) {
    debug("WMSGetMapOperation::mapPaintToX BEGIN");
    // зададим смещенную отображаемую область карты
    RECT maprect;
    maprect.left = offset_x;
    maprect.top = offset_y;
    maprect.right = offset_x + width;
    maprect.bottom = offset_y + height;


    // Вывести изображение карты в XImage (массив)
    memset(&xi, 0, sizeof (XIMAGEDESC));
    xi.Point = 0;
    int n;
//    if (screenDepth == 16) {
//        xi.Depth = 16;
//        xi.CellSize = 2;
//        n = 2;
//    } else {
        xi.Depth = 32;
        xi.CellSize = 4;
        n = 4;
//    }
    xi.Width = width;
    xi.Height = height;
    xi.RowSize = n * xi.Width;
    int xi_size = xi.RowSize * xi.Height;
    xi.Point = new char[xi_size];
    memset((void*) xi.Point, 255, xi_size);

    int sx = 0;
    int sy = 0;

    qInfo("hmap=%ld n=%d width=%d height=%d offset_x=%d offset_y=%d sx=%d sy=%d",
            hmap,    n,   width,   height,   offset_x,   offset_y,   sx,   sy);


    long int res = map->PaintToXImage(hmap, &xi, sx, sy, &maprect);
    if (res == 0) {
        qCritical("Ошибка при созднии изображения");
    }
    debug("WMSGetMapOperation::mapPaintToX END");
}

void WMSGetMapOperation::xImageDescToImage(QImage &image, XIMAGEDESC &xi,
        COLORREF backColor) {

    int blue = (backColor >> 16) & 0xff;
    int green = (backColor >> 8) & 0xff;
    int red = backColor & 0xff;
    int backColorRGB = qRgb(red, green, blue);

    register int ptr;
//    register int size;

//    register unsigned char *pp = 0;
//    pp = image.bits();
//    size = xi.Width * xi.Height;
//    if (screenDepth == 16) {
//        for (ptr = 0; ptr < size; ptr++) {
//            register unsigned short w;
//            w = ((unsigned short *) xi.Point)[ptr];
//            *(pp) = (w & 0x001F) << 3;
//            *(++pp) = (w & 0x07E0) >> 3;
//            *(++pp) = (w & 0xF800) >> 8;

//            ++++pp;
//        }
//    } else {
        ptr = 0;
        for (int row = 0; row < xi.Height; ++row) {
            for (int col = 0; col < xi.Width; ++col) {
                int b = xi.Point[ptr];
                int g = xi.Point[ptr + 1];
                int r = xi.Point[ptr + 2];
                int rgb = qRgb(r, g, b);
                QRgb rgba;
                if (rgb == backColorRGB) {
                    rgba = rgb & 0x00ffffff;
                } else {
                    rgba = rgb;
                }
                image.setPixel(col, row, rgba);
                ++++++++ptr;
            }
        }
//    }
}

void restart_server() {

    QString serverFileName = qApp->applicationFilePath();
    pid_t pid3 = fork();
    if (pid3 == 0) {
        // Дочерний процесс
        QStringList arguments = qApp->arguments();
        int argc = arguments.size();
        char* argv[argc + 1];
        for (int a = 0; a < argc; ++a) {
            argv[a] = const_cast<char*>(qPrintable(arguments.at(a)));
        }
        argv[argc] = NULL;
        char* serverFileName_c = const_cast<char*>(qPrintable(serverFileName));
        execv(serverFileName_c, argv);
        fprintf(stderr, "start_igis_server: exec()  error\n"); // сюда попадаем только при неудаче выполнения
        return;
    }
}
