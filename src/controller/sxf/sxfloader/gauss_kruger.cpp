#include "gauss_kruger.h"
#include "math.h"
#include "qstring.h"

int transformNormalized(double b_rad_ck42, double l_rad_ck42,
                        double* x_ck42, double* y_ck42,
                        int n){
//    double centralMeridian){


    double sinB = sin(b_rad_ck42);
    double cosB = cos(b_rad_ck42);
    double sin2B = sin(2 * b_rad_ck42);
    double sinB_2 = sinB * sinB;
    double sinB_4 = sinB_2 * sinB_2;
    double sinB_6 = sinB_4 * sinB_2;

//    int n = (int)((centralMeridian / M_PI * 180 + 3) / 6);
    double l = l_rad_ck42; // centralMeridian is aleady subtracted
    double l_2 = l * l;

    *x_ck42 = 6367558.4968 * b_rad_ck42 - sin2B *
                            (16002.8900 + 66.9607  * sinB_2 + 0.3515  * sinB_4
                    - l_2 * (1594561.25 + 5336.535 * sinB_2 + 26.790  * sinB_4 + 0.149   * sinB_6
                    + l_2 * (672483.4   - 811219.9 * sinB_2 + 5420.2  * sinB_4 - 10.6    * sinB_6
                    + l_2 * (278194.    - 830174.  * sinB_2 + 572434. * sinB_4 - 16010.  * sinB_6
                    + l_2 * (109500.    - 574700.  * sinB_2 + 863700. * sinB_4 - 398600. * sinB_6)))));
    *y_ck42 = (5 + 10 * n) * 1.e5 +
                    l * cosB * (6378245 + 21346.1415 * sinB_2 + 107.1590 * sinB_4 + 0.5977  * sinB_6
                    + l_2 * (1070204.16 - 2136826.66 * sinB_2 + 17.98    * sinB_4 - 11.99   * sinB_6
                    + l_2 * (270806.    - 1523417.   * sinB_2 + 1327645. * sinB_4 - 21701.  * sinB_6
                    + l_2 * (79690.     - 866190.    * sinB_2 + 1730360. * sinB_4 - 945460. * sinB_6))));

    return 1;
}

int  inverseTransformNormalized(double x_ck42, double y_ck42, double* b_rad_ck42, double* l_rad_ck42, int n){
    double b = x_ck42 / 6367558.4968;
    double sinb = sin(b);
    double cosb = cos(b);
    double sinb_2 = sinb * sinb;
    double sinb_4 = sinb_2 * sinb_2;

    double B0 = b + 2. * sinb * cosb * (0.00252588685 - 0.00001491860 * sinb_2
            + 0.00000011904 * sinb_4);
    double sinB0 = sin(B0);
    double cosB0 = cos(B0);
    double sin2B0 = sin(2 * B0);
    double sinB0_2 = sinB0 * sinB0;
    double sinB0_4 = sinB0_2 * sinB0_2;
    double sinB0_6 = sinB0_4 * sinB0_2;
\
    double z0 = (y_ck42 - (10 * n + 5) * 1.e5)/(6378245. * cosB0);
    double z0_2 = z0 * z0;
    double dB = - z0_2 * sin2B0 * (0.251684631 - 0.003369263 * sinB0_2 + 0.000011276 * sinB0_4
            - z0_2 * (0.10500614  - 0.04559916  * sinB0_2 + 0.00228901  * sinB0_4 - 0.00002987 * sinB0_6
            - z0_2 * (0.042858    - 0.025318    * sinB0_2 + 0.014346    * sinB0_4 - 0.001264   * sinB0_6
            - z0_2 * (0.01672     - 0.00630     * sinB0_2 + 0.01188     * sinB0_4 - 0.00328    * sinB0_6))));

    double l = z0  * (1.0000000000 - 0.0033467108 * sinB0_2 - 0.0000056002 * sinB0_4 - 0.0000000187 * sinB0_6
            - z0_2 * (0.16778975   + 0.16273586   * sinB0_2 - 0.00052490   * sinB0_4 - 0.00000846   * sinB0_6
            - z0_2 * (0.0420025    + 0.1487407    * sinB0_2 + 0.0059420    * sinB0_4 - 0.0000150    * sinB0_6
            - z0_2 * (0.01225      + 0.09477      * sinB0_2 + 0.03282      * sinB0_4 - 0.00034      * sinB0_6
            - z0_2 * (0.0038       + 0.0524       * sinB0_2 + 0.0482       * sinB0_4 + 0.0032      * sinB0_6)))));

    *b_rad_ck42 = B0 + dB;
    *l_rad_ck42 = l;

    return 1;
}


int gk2BL(double x, double y, double* b, double* l, int n){
  double centralMeridian = ((n - 1) * 6 + 3) * M_PI / 180;
  double x_ck42 = x;
  double y_ck42 = y;
  double b_rad_ck42;
  double l_rad_ck42;
//  qDebug("CM = %0.5f n=%d", centralMeridian/M_PI*180, n);
  inverseTransformNormalized(x_ck42, y_ck42, &b_rad_ck42, &l_rad_ck42, n);
  *b = b_rad_ck42;
  *l = l_rad_ck42 + centralMeridian;
  return  1;
}

int bl2GK(double b, double l, double* x, double* y, int n){
  double centralMeridian = ((n - 1) * 6 + 3) * M_PI / 180;
  double x_ck42;
  double y_ck42;
  double b_rad_ck42 = b;
  double l_rad_ck42 = l - centralMeridian;
  transformNormalized(b_rad_ck42, l_rad_ck42, &x_ck42, &y_ck42, n);
  *x = x_ck42;
  *y = y_ck42;
  return  1;
}
