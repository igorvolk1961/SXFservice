/**
  @file
  @author Stefan Frings
*/

#ifndef GLOBAL_H
#define GLOBAL_H

//#include "httpsessionstore.h"
#include "staticfilecontroller.h"
#include "filelogger.h"
#include "mapimpl.h"
#include <QHash>
#include <QPair>
#include <QByteArray>
#include <QDateTime>
#include <QWaitCondition>
#include <QMutex>
#include <QSet>
#include <QNetworkAccessManager>

#include "filepathrecord.h"
#include "sxfinforecord.h"
#include "hmaprecord.h"

using namespace stefanfrings;

/**
  Global objects that are shared by multiple source files
  of this project.
*/

///** Storage for session cookies */
//extern  HttpSessionStore* sessionStore;

/** Controller for static files */
extern  StaticFileController* staticFileController;

/** Redirects log messages to a file */
extern  FileLogger* logger;

extern int g_siuAnswerTimeout;
extern int g_draw_tile_attempt_count;
extern int g_draw_tile_attempt_timeout;
extern  QByteArray g_layersServiceUrl;
extern  int g_debug_mode;

extern  QByteArray g_ca_cert_path;
extern  long long g_ssl_verify_peer;
extern  long long g_ssl_verify_host;


extern QHash<QPair<QByteArray, QByteArray>, FilePathRecord*> g_layer_filepath_map;
extern pthread_mutex_t g_mutex_layers;
extern int g_layer_filepath_lifetime;

extern QHash<QByteArray, SxfInfoRecord*> g_layer_sxfinfo_map;
extern pthread_mutex_t g_mutex_sxfinfo;
extern int g_layer_sxfinfo_lifetime;

extern QHash<QByteArray, HmapRecord*> g_filePath_hmap_map;
extern pthread_mutex_t g_mutex_filePath_hmap;
extern int g_filePath_hmap_lifetime;

extern QWaitCondition g_hmapIsNotBuisy;
extern QMutex g_mutex_hmap;
extern QSet<HMAP> g_buisyHmaps;

extern QMutex g_mutex_draw_map;

extern IMap* map;

extern QNetworkAccessManager g_naManager;

#define CONV_KOI8_R 1
#define CONV_CP1251 126

char* convertFromUtf8(const char* text, char* buffer, size_t len_buffer, int fromEncoding);
char* convertToUtf8(const char* text, char* buffer, size_t len_buffer, int fromEncoding);

void trace(const char* text);

#endif // GLOBAL_H
