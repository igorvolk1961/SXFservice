#ifndef WMS_GETMAPOPERTAION_H
#define WMS_GETMAPOPERTAION_H

#include <QByteArray>
#include <QImage>
#include "mapimpl.h"

class WMSGetMapOperation {
public:
    WMSGetMapOperation(int projCode,
                       double minX, double minY, double maxX, double maxY,
                       int width, int height,
                       QByteArray &format);

    void process(const QByteArray &filePath, QImage &image);
private:
    void setMapView(HMAP hmap, int gutter,
            long int &offset_x, long int &offset_y);
    void mapPaintToX(HMAP hmap, int offset_x, int offset_y,
            XIMAGEDESC &xi);
    void xImageDescToImage(QImage &image, XIMAGEDESC &xi,
            COLORREF backColor);
private:
    int projCode;
    double minX;
    double minY;
    double maxX;
    double maxY;
    int width;
    int height;
    QByteArray format;

    double pixelWidthMM;
    double pixelHeightMM;
};

#endif // WMS_GETMAPOPERTAION_H
