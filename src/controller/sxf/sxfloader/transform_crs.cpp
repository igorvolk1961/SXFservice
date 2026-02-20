#include "transform_crs.h"
#include "math.h"
#include "qstring.h"

#define QABS(x) (((x)<0)?-(x):x)

//double a0 = 6378137.;
//double rf0 = 298.257223563;
//double b0 = a0 * (1.0 - 1.0/rf0);
//double e20 =  1. - (b0 * b0) /(a0 * a0);

double precision = 0.0001;

CRSTransformParams KRASOVSKY42(7, 23.57, -140.95, -79.8, -0.0, -0.35, -0.79, -0.22, 6378245.,          298.3);              //  1,       // Красовский 1942г.
CRSTransformParams WGS_76(3, 0., 0., 0., 0., 0., 0., 0.,                            6378135.0,         298.26);             //  2,       // Международный 1976г.
CRSTransformParams HEFORD(7, 595.48, 121.69, 515.35, 4.115, 2.9383, -0.853, -3.408, 6377397.155,       299.1528128);        //  3,       // Хейфорда 1909г.
CRSTransformParams CLARKE_80(3, 0., 0., 0., 0., 0., 0., 0.,                         6378249.144808011, 293.46630765562986); //  4,       // Кларка 1880г.
CRSTransformParams CLARKE_66(3, 0., 0., 0., 0., 0., 0., 0.,                         6378206.4,         294.9786982138982);  //  5,       // Кларка 1866г.
CRSTransformParams EVEREST_57(3, 0., 0., 0., 0., 0., 0., 0.,                        6377299.151,       300.8017255);        //  6,       // Эвереста 1857г.
CRSTransformParams BESSEL(3, 0., 0., 0., 0., 0., 0., 0.,                            6377397.155,       299.1528128);        //  7,       // Бесселя 1841г.
CRSTransformParams AIRY(3, 0., 0., 0., 0., 0., 0., 0.,                              6377563.396,       299.3249646);        //  8,       // Эри 1830г.
CRSTransformParams WGS_84(7, 0., 0., 0., 0., 0., 0., 0.,                            6378137.,          298.257223563);      //  9        // Международный 1984г.


CRSTransformParams* mm[]= {0, &KRASOVSKY42, &WGS_76, &HEFORD, &CLARKE_80, &CLARKE_66, &EVEREST_57, &BESSEL, &AIRY, &WGS_84};

double rollLongitude(double x) {
    return x - (2 * M_PI) * floor(x / (2 * M_PI) + 0.5);
}

void transformMolodensky(double& lat, double& lon, double& h, CRSTransformParams* m_src, CRSTransformParams* m_dst)
{
    double a = m_src->a;
    double b = a * (1. - 1. / m_src->rf);
    double a0 = m_dst->a;
    double b0 = a0 * (1. - 1. / m_dst->rf);
    double da    =  a0 - a;
    double a_b   =  a / b;
    double b_a   =  b / a;
    double daa   =  da * a;
    double df    =  (a0 - b0) / a0 - (a - b)/a;
    double e2 =  1. - (b * b) / (a * a);


        double sinX = sin(lon);
        double cosX = cos(lon);
        double sinY = sin(lat);
        double cosY = cos(lat);
        double sin2Y = sinY * sinY;
        double Rn = a / sqrt(1. - e2 * sin2Y);
        double Rm = Rn * (1. - e2) / (1. - e2 * sin2Y);

        double y = lat + (m_src->dz * cosY - sinY *(m_src->dy * sinX + m_src->dx * cosX) + da * (Rn * e2 * sinY * cosY) +
                  df * (Rm * a_b + Rn * b_a ) * sinY * cosY) / (Rm + h);
        double x = lon + (m_src->dy * cosX - m_src->dx * sinX) / ((Rn + h) * cosY);
        if (QABS(y) > M_PI_2) {
            lon = 0.0;
            lat = (y > 0.0) ? 90.0 : -90.0;
        } else {
            lon = rollLongitude(x);
            lat = y;
        }
        h = h + m_src->dx * cosY * cosX + m_src->dy * cosY * sinX + m_src->dz * sinY + df * b_a * Rn * sin2Y - daa / Rn;
}

void transformGeocentic(double& x, double& y, double& z, CRSTransformParams* m){
    double s = 1 + m->ppm / 1.e+6;
    double rs = s * M_PI /(180 * 3600);
//    qDebug("%0.8f %0.8f %0.8f %0.8f", m->dx, s, -m->ez * rs,  m->ey * rs );
//    qDebug("%0.8f %0.8f %0.8f %0.8f", m->dy, +m->ez * rs, s,  -m->ex * rs  );
//    qDebug("%0.8f %0.8f %0.8f %0.8f", m->dz, -m->ey * rs, + m->ex * rs, s);
    double xx =           s * x - m->ez * rs * y + m->ey * rs * z + m->dx;
    double yy = +m->ez * rs * x +          s * y - m->ex * rs * z + m->dy;
    double zz = -m->ey * rs * x + m->ex * rs * y +          s * z + m->dz;
    x = xx;
    y = yy;
    z = zz;
}

void geodezicToGeocentic(double  b, double  l, double  h,
                         double& x, double& y, double& z,
                         double  a, double  e2) {
    double cosB = cos(b);
    double sinB = sin(b);
    double cosL = cos(l);
    double sinL = sin(l);
    double N = a/sqrt(1 - e2 * sinB * sinB);
    x = (N + h) * cosB * cosL;
    y = (N + h) * cosB * sinL;
    z = ((1 - e2) * N + h) * sinB;
}

void geocenticToGeodezic(double  x, double  y, double  z,
                         double& lat, double& lon, double& h,
                         double  a, double e2) {
    double D = sqrt(x * x + y * y);
    if (D == 0){
        lat = M_PI * x / (2 * QABS(z));
        lon = 0.;
        double sinB = sin(lat);
        h = z * sinB - a * sqrt(1. - e2 * sinB * sinB);
    } else {
        double La = QABS(asin(y / D));
        if ((y < 0.) && (x > 0.)) {
            lon = 2 * M_PI - La;
        } else
        if ((y < 0.) && (x < 0.)) {
            lon = M_PI + La;
        } else
        if ((y > 0.) && (x < 0.)) {
            lon = M_PI - La;
        } else
        if ((y > 0.) && (x > 0.)) {
            lon = La;
        } else
        if ((y == 0.) && (x > 0.)) {
            lon = 0.;
        } else
        if ((y == 0.) && (x < 0.)) {
            lon = M_PI;
        }
        lon = rollLongitude(lon);
        if (z == 0){
            lat = 0;
            h = D - a;
        } else {
            double r = sqrt(x * x + y * y + z * z);
            double c = asin(z / r);
            double p = e2 * a / (2. * r);
            double d;
            double s1 = 0;
            lat = c + s1;
            do {
                double sinb = sin(lat);
                double s2 = asin(p * sin(2. * lat) / sqrt(1. - e2 * sinb * sinb));
                d = QABS(s2 - s1);
                s1 = s2;
                lat = c + s1;
            } while (d > precision);
            double sinb = sin(lat);
            h = D * cos(lat) + z * sinb - a * sqrt(1. - e2 * sinb * sinb);
        }
    }
}

void transformCRS(double& lat, double& lon, double& h, int ellipsoide_src, int ellipsoide_dst){
    double dl = 0;
    if (lon >= M_PI) {
//    while (lon >= M_PI) {
        lon -= 2 * M_PI;
        dl +=  2 * M_PI;
    }
    if (lon < -M_PI) {
//    while (lon < -M_PI) {
        lon += 2 * M_PI;
        dl -=  2 * M_PI;
    }
    CRSTransformParams* m_src = mm[ellipsoide_src];
    CRSTransformParams* m_dst = mm[ellipsoide_dst];
    double x;
    double y;
    double z;
    if (m_src->type == 3) {
      transformMolodensky(lat, lon, h, m_src, m_dst);
    } else
    if (m_src->type == 7) {
      double a_src = m_src->a;
      double b_src = a_src  * (1. - 1./ m_src->rf);
      double e2_src =  1. - (b_src * b_src) /(a_src * a_src);

      double a_dst = m_dst->a;
      double b_dst = a_dst  * (1. - 1./ m_dst->rf);
      double e2_dst =  1. - (b_dst * b_dst) /(a_dst * a_dst);
      geodezicToGeocentic(lat, lon, h, x, y, z, a_src, e2_src);
      transformGeocentic(x, y, z, m_src/*, m_dst*/);
      geocenticToGeodezic(x, y, z, lat, lon, h, a_dst, e2_dst);
      lon += dl;
    } else {
       return;
    }
}


