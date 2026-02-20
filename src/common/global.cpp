/**
  @file
  @author Stefan Frings
*/

#include "global.h"
#include "myexception.h"
#include "iconv.h"

//HttpSessionStore* sessionStore;
StaticFileController* staticFileController;
FileLogger* logger;
IMap* map;

int g_siuAnswerTimeout;
int g_draw_tile_attempt_count;
int g_draw_tile_attempt_timeout;
QByteArray g_layersServiceUrl;
int g_debug_mode;

QByteArray g_ca_cert_path;
long long g_ssl_verify_peer = 1L;
long long g_ssl_verify_host = 1L;

iconv_t iconv_cd_utf8_koi8_r;
iconv_t iconv_cd_utf8_cp1251;
iconv_t iconv_cd_koi8_r_utf8;
iconv_t iconv_cd_cp1251_utf8;

QHash<QPair<QByteArray, QByteArray>, FilePathRecord*> g_layer_filepath_map;
pthread_mutex_t g_mutex_layers;
int g_layer_filepath_lifetime;

QHash<QByteArray, SxfInfoRecord*> g_layer_sxfinfo_map;
pthread_mutex_t g_mutex_sxfinfo;
int g_layer_sxfinfo_lifetime;

QHash<QByteArray, HmapRecord*> g_filePath_hmap_map;
pthread_mutex_t g_mutex_filePath_hmap;
int g_filePath_hmap_lifetime;

QWaitCondition g_hmapIsNotBuisy;
QMutex g_mutex_hmap;
QSet<HMAP> g_buisyHmaps;

QMutex g_mutex_draw_map;

QNetworkAccessManager g_naManager;

FILE* g_df = fopen("/usr/local/src/tmp/trace.txt", "w");

void trace(const char* text){
//  g_df = fopen("/usr/local/src/tmp/trace.txt", "a");
//  if (g_df) {
//    fprintf(g_df, text);
//    fclose(g_df);
//  } else {
//    throw MyException("Cannt open trace file");
//  }
}

char* convertFromUtf8(const char* text, char* buffer, size_t len_buffer, int toEncoding){
    iconv_t iconv_cd;
    switch (toEncoding) {
    case CONV_KOI8_R: {
        if (iconv_cd_koi8_r_utf8 == 0){
            iconv_cd_koi8_r_utf8 = iconv_open("KOI8-R", "UTF-8");
        }
        iconv_cd = iconv_cd_koi8_r_utf8;
        break;
    }
    case CONV_CP1251: {
        if (iconv_cd_cp1251_utf8 == 0){
            iconv_cd_cp1251_utf8 = iconv_open("cp1251", "UTF-8");
        }
        iconv_cd = iconv_cd_cp1251_utf8;
        break;
    }
    default: iconv_cd = 0;
    }

    size_t len_src = strlen(text);
    size_t len_dst = len_buffer;
    memset(buffer, 0, len_buffer);
    if (iconv_cd == 0) {
        strcpy(buffer, text);
        return buffer;
    }

    char* in = const_cast<char*>(text);
    char* out = buffer;
    long int res = iconv(iconv_cd, &in, &len_src,
                 &out, &len_dst);
    if (res == -1){
        const char* message;
        switch (errno){
        case E2BIG:
          message = "Error in semantic convertion to koi8: errno=E2BIG";
          break;
        case EILSEQ:
          message = "Error in semantic convertion to koi8: errno=EILSEQ";
            break;
        case EINVAL:
          message = "Error in semantic convertion to koi8: errno=EINVAL";
            break;
        default:
          message = "Error in semantic convertion to koi8: errno=%2";
        }
        throw MyException(message);
    }
    return buffer;
}

char* convertToUtf8(const char* text, char* buffer, size_t len_buffer, int fromEncoding){
    iconv_t iconv_cd;
    switch (fromEncoding) {
    case CONV_KOI8_R: {
        if (iconv_cd_utf8_koi8_r == 0){
            iconv_cd_utf8_koi8_r = iconv_open("UTF-8", "KOI8-R");
        }
        iconv_cd = iconv_cd_utf8_koi8_r;
        break;
    }
    case CONV_CP1251: {
        if (iconv_cd_utf8_cp1251 == 0){
            iconv_cd_utf8_cp1251 = iconv_open("UTF-8", "cp1251");
        }
        iconv_cd = iconv_cd_utf8_cp1251;
        break;
    }
    default: iconv_cd = 0;
    }

    size_t len_src = strlen(text);
    size_t len_dst = len_buffer;
    memset(buffer, 0, len_buffer);
    if (iconv_cd == 0) {
        strcpy(buffer, text);
        return buffer;
    }

    char* in = const_cast<char*>(text);
    char* out = buffer;
    long int res = iconv(iconv_cd, &in, &len_src,
                 &out, &len_dst);
    if (res == -1){
        const char* message;
        switch (errno){
        case E2BIG:
          message = "Error in semantic convertion to koi8: errno=E2BIG";
          break;
        case EILSEQ:
          message = "Error in semantic convertion to koi8: errno=EILSEQ";
            break;
        case EINVAL:
          message = "Error in semantic convertion to koi8: errno=EINVAL";
            break;
        default:
          message = "Error in semantic convertion to koi8: errno=%2";
        }
        throw MyException(message);
    }
    return buffer;
}
