#include "layeraccesschecker.h"
#include "global.h"
#include "sxfutils.h"
#include "myexception.h"
#include <QList>
//#include <QEventLoop>
//#include <QNetworkAccessManager>
//#include <QNetworkRequest>
//#include <QNetworkReply>
//#include <QUrl>
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonDocument>
#include <QTimer>
#include <QDateTime>

#include <curl/curl.h>

LayerAccessChecker::LayerAccessChecker():QObject(){
}

QByteArray LayerAccessChecker::postRequest(QJsonArray &layerArray, QByteArray & jsessionId){
        debug("LayerAccessChecker::postRequest BEGIN");
        QJsonObject outputJsonObject;
        outputJsonObject.insert("layers", layerArray);
        const QByteArray outputBody = QJsonDocument(outputJsonObject).toJson();
        const char* outputBody_c = outputBody.data();

        QByteArray cookie;
        cookie.append("JSESSIONID=");
        cookie.append(jsessionId);
        const char* cookie_c = cookie.data();

        struct MemoryStruct chunk;

        chunk.memory = (char*)malloc(1);  /* will be grown as needed by the realloc */
        chunk.size = 0;    /* no data at this point */

        CURLcode res;
        /* get a curl handle */
        CURL* curl = curl_easy_init();
        if (curl) {
            debug(QString("LayerAccessChecker::postRequest: url=%1").arg(g_layersServiceUrl.data()));
            debug(QString("LayerAccessChecker::postRequest: body=%1").arg(outputBody_c));
            struct curl_slist* headers = NULL;
            headers = curl_slist_append(headers,"Content-Type: application/json" );

            curl_easy_setopt(curl, CURLOPT_URL, qPrintable(g_layersServiceUrl));

            curl_easy_setopt(curl, CURLOPT_POSTFIELDS, outputBody_c);
            curl_easy_setopt(curl, CURLOPT_POSTFIELDSIZE, strlen(outputBody_c));
            curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
            curl_easy_setopt(curl, CURLOPT_COOKIE, cookie_c);

            curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, writeMemoryCallback);
            curl_easy_setopt(curl, CURLOPT_WRITEDATA, (void *)&chunk);

            curl_easy_setopt(curl, CURLOPT_VERBOSE, 1L);

            debug(QString("LayerAccessChecker::postRequest: g_ca_cert_path = %1").arg(QString(g_ca_cert_path)));
            if (g_ca_cert_path.length() > 0) {
                debug(QString("LayerAccessChecker::postRequest: g_ssl_verify_peer = %1").arg(g_ssl_verify_peer));
                debug(QString("LayerAccessChecker::postRequest: g_ssl_verify_host = %1").arg(g_ssl_verify_host));
                curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, g_ssl_verify_peer);
                curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST, g_ssl_verify_host);
                curl_easy_setopt(curl, CURLOPT_CAINFO, qPrintable(g_ca_cert_path));
            }

            res = curl_easy_perform(curl);
            if(res != CURLE_OK){
                debug(QString("LayerAccessChecker::postRequest: curl_easy_perform() failed: %1").arg(QString(curl_easy_strerror(res))));
              fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
            }

            curl_slist_free_all(headers);
            curl_easy_cleanup(curl);
        }
        QByteArray inputBody(chunk.memory);  // Получаем результат запроса
        debug(QString("LayerAccessChecker::postRequest: result.length=%1").arg(strlen(inputBody.data())));
        debug(QString("LayerAccessChecker::postRequest: result='%1'").arg(inputBody.data()));
        debug("LayerAccessChecker::postRequest END");
        return inputBody;
}

//QByteArray LayerAccessChecker::postRequest(QJsonArray &layerArray, QByteArray & jsessionId){
//    QJsonObject outputJsonObject;
//    outputJsonObject.insert("layers", layerArray);
//    const QByteArray outputBody = QJsonDocument(outputJsonObject).toJson();
//    QByteArray cookie;
//    cookie.append("JSESSIONID=");
//    cookie.append(jsessionId);

//    QUrl url(g_layersServiceUrl);
//    QNetworkRequest request(url);
//    request.setHeader(QNetworkRequest::CookieHeader, cookie);
//    QNetworkAccessManager naManager;
//    QNetworkReply* reply = naManager.post(request, outputBody);

//    QEventLoop eventLoop;
//    QObject::connect(reply, SIGNAL(finished()), &eventLoop, SLOT(quit()));
//    QTimer::singleShot(g_siuAnswerTimeout, &eventLoop, SLOT(quit()));
//    eventLoop.exec();

//    QNetworkReply::NetworkError error = reply->error();
//    if (error != QNetworkReply::NoError) {
//      QString errorString = reply->errorString();
//      throw new MyException(QString("Error while quering right access: %1").arg(errorString));
//    }
//    QByteArray inputBody = reply->readAll();  // Получаем результат запроса
//    reply->deleteLater();
//    return inputBody;
//}

void LayerAccessChecker::checkLayerAccess(QByteArray &layers, QByteArray &jsessionId, QList<LayerFilePathRecord*> &layerFilePathList){
  debug("LayerAccessChecker::checkLayerAccess BEGIN");

  jsessionId = QByteArray::fromBase64(jsessionId);

  QJsonArray layerArray;
  QList<QByteArray> layerList = layers.split(',');
  for (int j = 0; j < layerList.size(); ++j){  // Проверяем, есть ли имя слоя в кэше слоев, доступных для данной сессии
      QByteArray layerName = layerList.at(j);

      QPair<QByteArray, QByteArray> key = qMakePair(layerName, jsessionId);
      pthread_mutex_init(&g_mutex_layers, NULL);
      bool foundLayer = g_layer_filepath_map.contains(key);
      if (!foundLayer) {
          pthread_mutex_destroy(&g_mutex_layers);
        QJsonObject layerObject;  // Составляем запрос на проверку прав доступа к слою в данной сессии
        layerObject.insert("layerName", QString(layerName));
        layerArray.append(layerObject);
      } else {
        QByteArray filePath = g_layer_filepath_map[key]->getFilePath();
        QByteArray sourceFilePath = g_layer_filepath_map[key]->getSourceFilePath();
        pthread_mutex_destroy(&g_mutex_layers);

        layerFilePathList.append(new LayerFilePathRecord(layerName, filePath, sourceFilePath));  // формируем список доступных слоев
      }
  }
  if (layerArray.size() > 0) { // Запрос не пустой - отправляем на сервер
    QByteArray inputBody = postRequest(layerArray, jsessionId);
                                  // Разбираем ответ
    QJsonObject inputJsonObject =  QJsonDocument::fromJson(inputBody).object();
    if (inputJsonObject.contains("layers") && inputJsonObject["layers"].isArray()){
       QJsonArray inputLayers = inputJsonObject["layers"].toArray();
       for (int j = 0; j < inputLayers.size(); ++j){
           QJsonObject layerObject =  inputLayers[j].toObject();
           if (layerObject.contains("filePath") &&   // Если есть права доступа к слою, то
               layerObject.contains("layerName") &&  // в ответе будет filePath
//               layerObject.contains("sourceFilePath") &&
//               layerObject["sourceFilePath"].isString() &&
               layerObject["filePath"].isString() &&
               layerObject["layerName"].isString()){
               QByteArray sourceFilePath;
               if (layerObject.contains("sourceFilePath") &&
                   layerObject["sourceFilePath"].isString()) {
                 sourceFilePath.append(layerObject["sourceFilePath"].toString());
                 sourceFilePath = sourceFilePath.replace("\\","/")
                                  .replace("e:/common","/media/sf_common");

               }
               QByteArray filePath;
               filePath.append(layerObject["filePath"].toString());
               filePath = filePath.replace("\\","/")
                                .replace("e:/common","/media/sf_common");



               QByteArray layerName;
               layerName.append(layerObject["layerName"].toString());

               layerFilePathList.append(new LayerFilePathRecord(layerName, filePath, sourceFilePath));  //дополняем список доступных слоев

               // сохраняем имя слоя в кэше слоев, доступных для данной сессии
               QPair<QByteArray, QByteArray> key = qMakePair(layerName, jsessionId);
               pthread_mutex_init(&g_mutex_layers, NULL);


               g_layer_filepath_map.insert(key, new FilePathRecord(filePath, sourceFilePath));
               pthread_mutex_destroy(&g_mutex_layers);
           }
       }
    } else {
      if (inputJsonObject.contains("error")) {
          QString error = inputJsonObject["error"].toString();
          throw new MyException("LayerAccessChecker::checkLayerAccess: " + error);
      }
       throw new MyException("LayerAccessChecker::checkLayerAccess: Not found layers in answer");
    }
  }
  debug("LayerAccessChecker::checkLayerAccess END");
}

size_t LayerAccessChecker::writeMemoryCallback(void *contents, size_t size, size_t nmemb, void *userp)
{
  debug("LayerAccessChecker::writeMemoryCallback: BEGIN");
  size_t realsize = size * nmemb;
  struct MemoryStruct *mem = (struct MemoryStruct *)userp;

  char *ptr = (char*)realloc(mem->memory, mem->size + realsize + 1);
  if(ptr == NULL) {
    debug("LayerAccessChecker::writeMemoryCallback: not enough memory (realloc returned NULL)\n");
    return 0;
  }

  mem->memory = ptr;
  memcpy(&(mem->memory[mem->size]), contents, realsize);
  mem->size += realsize;
  mem->memory[mem->size] = 0;

  debug(QString("LayerAccessChecker::writeMemoryCallback: mem->memory='%1'").arg(mem->memory));
  debug("LayerAccessChecker::writeMemoryCallback: END");
  return realsize;
}
