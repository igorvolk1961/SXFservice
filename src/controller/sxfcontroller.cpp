#include "sxfcontroller.h"
#include "global.h"
#include "hmaprecord.h"
#include "myexception.h"
#include "sxf/sxftomapconverter.h"
#include "sxf/heightmatrixbuilder.h"
#include "sxfinfo.h"
#include <QJsonDocument>
#include <QJsonArray>
#include <QDebug>
#include <QTextCodec>
#include <QLibrary>
#include <QFileInfo>
#include <QDir>
#include <QDateTime>
#include <string.h>
#include "mapimpl.h"

//#include "gisapi.h"

pthread_mutex_t mutex;

SxfController::SxfController(const QSettings */*settings*/){

}

/** Generates the response */
void SxfController::service(HttpRequest& request, HttpResponse& response){
    QByteArray path=request.getPath();

    QByteArray inputBody = request.getBody();
    QJsonParseError jsonParseError;
    QJsonDocument json = QJsonDocument::fromJson(inputBody, &jsonParseError);

    QByteArray outputBody("");
    if (jsonParseError.error != QJsonParseError::NoError) {
        buildErrorMessage(QString("JsonParser:%1 offset=%2").
                          arg(jsonParseError.errorString()).
                          arg(jsonParseError.offset),
                          outputBody);
    } else {
        if (path.startsWith("/sxf/init")){
          init(json.object(), outputBody);
        } else
        if (path.startsWith("/sxf/sxfToMap")){
          sxfToMap(json.object(), outputBody);
        } else
        if (path.startsWith("/sxf/prepareRsw")){
          prepareRsw(json.object(), outputBody);
        } else
        if (path.startsWith("/sxf/prepareMtw")){
          prepareMtw(json.object(), outputBody);
        } else
        if (path.startsWith("/sxf/mapToMtw")){
          mapToMtw(json.object(), outputBody);
        } else
        if (path.startsWith("/sxf/closeMap")){
          closeMap(json.object(), outputBody);
        } else
        if (path.startsWith("/sxf/getInfoSxf")){
          getInfoSxf(json.object(), outputBody);
        } else {
            buildErrorMessage(QString("Unknown request %1").
                              arg(QString(path)),
                              outputBody);
        }
    }

    response.setHeader("Content-Type", "application/json; charset=UTF-8");
    response.write(outputBody,true);
}

void SxfController::buildErrorMessage(const QString &errorString, QByteArray &outputBody){
    outputBody.append("{");
    outputBody.append("\"error\":\"" + errorString + "\"");
    outputBody.append("}");
}

void SxfController::init(const QJsonObject &input, QByteArray &outputBody){
    QByteArray layersServiceUrl;
    if (input.contains("layersServiceUrl") && input["layersServiceUrl"].isString()) {
        layersServiceUrl = input["layersServiceUrl"].toString().toLatin1();
        qDebug("layersServiceUrl=%s", qPrintable(layersServiceUrl));
    } else {
//       buildErrorMessage("layersServiceUrl not found in input", outputBody);
//       return;
    }

    int debug_mode = 0;
    if (input.contains("debug_mode") && input["debug_mode"].isDouble()) {
        debug_mode = input["debug_mode"].toInt();
        qDebug("debug_mode=%d", debug_mode);
    }

    pthread_mutex_init(&mutex, NULL);
    g_layersServiceUrl = layersServiceUrl;
    g_debug_mode = debug_mode;
    pthread_mutex_destroy(&mutex);

    try {
      try {
//         loadGisLib();
//        SxfToMapConverter::setCommonRscPath("/usr/local/GISCore-9.20.0/lib");
      } catch (MyException myException) {
            throw MyException(myException);
      } catch (const char* message) {
            throw MyException(message);
      } catch (...) {
            throw MyException("Unknown exception in loadGisLib");
      }
    } catch(MyException myException) {
         buildErrorMessage(myException.d, outputBody);
        return;
    }

    outputBody.append("{\n");
    outputBody.append(QString("  \"accepted\": %1").arg(true));
    outputBody.append("\n}");
}

void SxfController::sxfToMap(const QJsonObject &input, QByteArray &outputBody){
    QByteArray sxfPath;
    QByteArray rscPath;
    QByteArray dirPath;
    QByteArray mapPath;
    QByteArray projCode;
    QByteArray layerName;
    bool transformed;

    if (input.contains("sxfPath") && input["sxfPath"].isString()) {
        sxfPath = input["sxfPath"].toString().toUtf8();
        qDebug("sxfPath=%s", qPrintable(sxfPath));
    }
    if (input.contains("rscPath") && input["rscPath"].isString()) {
        rscPath = input["rscPath"].toString().toUtf8();
        qDebug("rscPath=%s", qPrintable(rscPath));
    }
    if (input.contains("dirPath") && input["dirPath"].isString()) {
        dirPath = input["dirPath"].toString().toUtf8();
        qDebug("dirPath=%s", qPrintable(dirPath));
    }
    if (input.contains("mapPath") && input["mapPath"].isString()) {
        mapPath = input["mapPath"].toString().toUtf8();
        qDebug("mapPath=%s", qPrintable(mapPath));
    }
    if (input.contains("projCode") && input["projCode"].isString()) {
        projCode = input["projCode"].toString().toLatin1();
        qDebug("projCode=%s", qPrintable(projCode));
    }
    if (input.contains("layerName") && input["layerName"].isString()) {
        layerName = input["layerName"].toString().toLatin1();
        qDebug("layerName=%s", qPrintable(layerName));
    }
    if (input.contains("transformed") && input["transformed"].isBool()) {
        transformed = input["transformed"].toBool();
        qDebug("transformed=%d", transformed);
    }

    if (!transformed && !layerName.contains(":original_")){
        layerName = layerName.replace(":",":original_");
    }

    try {
      try {
         if (sxfPath.isEmpty() && dirPath.isEmpty()) {
           throw MyException("Both sxfPath and dirPath are not defined");
         }
         if (!sxfPath.isEmpty() && rscPath.isEmpty()) {
             throw MyException("rscPath not defined");
         }

         if (!sxfPath.isEmpty() && !rscPath.isEmpty()) {
           sxfPath = sxfPath.replace("\\","/")
                          .replace("e:/common","/media/sf_common");
           rscPath = rscPath.replace("\\","/")
                          .replace("e:/common","/media/sf_common");
         }
         if (!dirPath.isEmpty()) {
           dirPath = dirPath.replace("\\","/")
                          .replace("e:/common","/media/sf_common");
         }

         QString filePath;
         if (!dirPath.isEmpty()) {
             filePath = dirPath;
         } else {
             filePath = sxfPath;
         }

         if (mapPath.isEmpty()) {
            QFileInfo fi(filePath);
            QString dirPath = fi.absolutePath();
            QString baseName = fi.baseName();
            if (transformed) {
              mapPath.append(dirPath + "/" + baseName + "/" + baseName + ".map");
            } else {
                mapPath.append(dirPath + "/" + baseName + "_original/" + baseName + ".map");
            }
         }
         QFileInfo fi1(mapPath);
         QDir mapDir = fi1.absoluteDir();
         if (!mapDir.exists()) {
             mapDir.mkpath(fi1.absolutePath());
         }
         if (layerName.isEmpty()) {
             QFileInfo fi(sxfPath);
             layerName.append(fi.baseName());
         }

         if (!QFile::exists(mapPath)) {
           HMAP hmap;
           if (!dirPath.isEmpty()) {
             hmap = SxfToMapConverter::dirToMap(dirPath, mapPath, transformed);
           } else {
             hmap = SxfToMapConverter::sxfToMap(sxfPath, rscPath, mapPath, transformed);
           }
           saveLayerInfo(hmap, layerName, sxfPath, transformed);
           map->CloseData(hmap);
         } else {  // Вообще говоря, файла быть не должно (он должен быть удален ранее при отмене публикации),
                   // но иногда этот файл удерживает какой-то процесс, что приводит к ошибке публикации
                   // В этом случае попробуем просто открыть уже имеющийся файл
           qWarning("Обнаружен не удаленный файл %s. Используем его", mapPath.data());
           HMAP hmap = map->OpenData(mapPath.data(), GENERIC_READ);
           if(hmap == 0) {
               throw MyException(QString("Не могу открыть файл %1").arg(mapPath.data()));
           }
           saveLayerInfo(hmap, layerName, sxfPath, transformed);
           map->CloseData(hmap);
         }

         outputBody.append("{\n");
         outputBody.append("  \"layerName\": \"").append(layerName).append("\",\n");
         outputBody.append("  \"mapPath\": \"").append(mapPath).append("\"\n");
         outputBody.append("\n}");
         return;
      } catch (MyException myException) {
            throw MyException(myException);
      } catch (const char* message) {
            throw MyException(message);
      } catch (...) {
            throw MyException("sxfToMap  Unknown exception");
      }
    } catch(MyException myException) {
         buildErrorMessage(myException.d, outputBody);
        return;
    }
    outputBody.append("{}");
}

void SxfController::closeMap(const QJsonObject &input, QByteArray &outputBody){
    QByteArray layerName;
    QByteArray jsessionId;

    if (input.contains("layerName") && input["layerName"].isString()) {
        layerName = input["layerName"].toString().toLatin1();
        qDebug("layerName=%s", layerName.constData());
    }
    if (input.contains("jsessionId") && input["jsessionId"].isString()) {
        layerName = input["jsessionId"].toString().toLatin1();
        qDebug("jsessionId=%s", jsessionId.constData());
    }
    try {
      try {
         if (layerName.isEmpty()) {
           throw MyException("layerName not defined");
         }
         closeLayer(layerName, jsessionId);

         outputBody.append("{\n");
         outputBody.append("  \"layerName\": \"").append(layerName).append("\",\n");
         outputBody.append("  \"closed\": true\n");
         outputBody.append("\n}");
         return;
      } catch (MyException myException) {
            throw MyException(myException);
      } catch (const char* message) {
            throw MyException(message);
      } catch (...) {
            throw MyException("sxfToMap  Unknown exception");
      }
    } catch(MyException myException) {
         buildErrorMessage(myException.d, outputBody);
        return;
    }
    outputBody.append("{}");
}

void SxfController::getInfoSxf(const QJsonObject &input, QByteArray &outputBody){
    QString sxfPath;
    if (input.contains("sxfPath") && input["sxfPath"].isString()) {
        sxfPath = input["sxfPath"].toString();
        qDebug("sxfPath=%s", qPrintable(sxfPath));
    }
    try {
      try {
            SxfInfo sxfInfo(sxfPath);
            sxfInfo.parsePassport(outputBody);
      } catch (MyException myException) {
            throw MyException(myException);
      } catch (const char* message) {
            throw MyException(message);
      } catch (...) {
            throw MyException("getIncodeForExcode  Unknown exception");
      }
    } catch(MyException myException) {
         buildErrorMessage(myException.d, outputBody);
        return;
    }
}

void SxfController::loadGisLib(){
//    QLibrary libmapacces("mapacces");
//    if (!libmapacces.load()) {
//        throw MyException(qPrintable(QString("Library %1 not found").arg("mapacces")));
//    }
//    QLibrary libmapvecex("mapvecex");
//    bool loaded = libmapvecex.load();
//    if (!loaded) {
//        throw MyException(qPrintable(QString("Library %1 not found").arg("mapvecex")));
//    }

//    if (!(_GetInfoSxf = (GET_INFO_SXF) libmapvecex.resolve("GetInfoSxf")))  {
//        throw MyException(qPrintable(QString("Function %1 not found").arg("GetInfoSxf")));
//    }

//    if(!(_mapGetSxfInfoByName =  livmapvecex.resolve("mapGetSxfInfoByName"))) {
//         throw MyException(qPrintable(QString("Function %1 not found").arg("mapGetSxfInfoByName")));
//    }

}

void SxfController::saveLayerInfo(HMAP hmap, QByteArray &layerName,
                                  QByteArray& sxfFilePath,
                                  bool transformed){
    SxfInfoRecord* sxfInfoRecord;
    pthread_mutex_init(&g_mutex_sxfinfo, NULL);
    if (!g_layer_sxfinfo_map.contains(layerName)){
        pthread_mutex_destroy(&g_mutex_sxfinfo);

        sxfInfoRecord = new SxfInfoRecord();
        SxfInfo sxfInfo(sxfFilePath);
        sxfInfo.getPassport(hmap, sxfInfoRecord, transformed);

        pthread_mutex_init(&g_mutex_sxfinfo, NULL);
        g_layer_sxfinfo_map[layerName] = sxfInfoRecord;
    } else {
      sxfInfoRecord = g_layer_sxfinfo_map[layerName];
    }
    pthread_mutex_destroy(&g_mutex_sxfinfo);
}

void SxfController::copyLayerInfo(QByteArray &baseLayerName, QByteArray &layerName, long int epsg){
    SxfInfoRecord* sxfInfoRecord;
    pthread_mutex_init(&g_mutex_sxfinfo, NULL);
    if (!g_layer_sxfinfo_map.contains(layerName)){
        if (!g_layer_sxfinfo_map.contains(baseLayerName)){
            throw MyException(qPrintable(QString("Layer Info for layer %1 not found").arg(baseLayerName.constData())));
        }
        sxfInfoRecord = g_layer_sxfinfo_map[baseLayerName];
        sxfInfoRecord->setEPSG(epsg);
        g_layer_sxfinfo_map[layerName] = sxfInfoRecord;
    } else {
//      sxfInfoRecord = g_layer_sxfinfo_map[layerName];
    }
    pthread_mutex_destroy(&g_mutex_sxfinfo);
}


void SxfController::closeLayer(QByteArray &layer, QByteArray &jsessionId){
    QByteArray mapFilePath;
    pthread_mutex_init(&g_mutex_layers, NULL);
    QList<QPair<QByteArray, QByteArray>> keys = g_layer_filepath_map.keys();
    for (int j=0; j<keys.size(); ++j){
        QPair<QByteArray, QByteArray> aKey = keys.at(j);
        if (aKey.first == layer) {
            FilePathRecord* filePathRecord = g_layer_filepath_map[aKey];
            mapFilePath = filePathRecord->getFilePath();
        }
    }
//    if (g_layer_filepath_map.contains(key)){
//        FilePathRecord* filePathRecord = g_layer_filepath_map[key];
//        mapFilePath = filePathRecord->getFilePath();
//    }
    pthread_mutex_destroy(&g_mutex_layers);

    if (!mapFilePath.isEmpty()) {
        HmapRecord* hmapRecord = NULL;
        pthread_mutex_init(&g_mutex_filePath_hmap, NULL);
        if (g_filePath_hmap_map.contains(mapFilePath)){
            hmapRecord = g_filePath_hmap_map[mapFilePath];
        }
        if (hmapRecord != 0) {
            HMAP hmap = hmapRecord->getHmap();
            while (true) {
                g_mutex_hmap.lock();
                if (g_buisyHmaps.contains(hmap)){ // если карта занята, ждем
                  g_hmapIsNotBuisy.wait(&g_mutex_hmap);
                } else {                          // если карта не занята, записываем в список занятых
                    g_buisyHmaps.insert(hmap);
                    g_mutex_hmap.unlock();
                    break;
                }
                g_mutex_hmap.unlock();
            }

            g_filePath_hmap_map.remove(mapFilePath);
            delete hmapRecord;          // удаляем карту

            g_mutex_hmap.lock();
            map->CloseData(hmap);
            g_buisyHmaps.remove(hmap);  // высвобождаем удаленную карту
            g_hmapIsNotBuisy.wakeOne();
            g_mutex_hmap.unlock();

        }
        pthread_mutex_destroy(&g_mutex_filePath_hmap);

    }
}

void SxfController::prepareRsw(const QJsonObject &input, QByteArray &outputBody){
    QByteArray filePath;
    QByteArray layerName;
    if (input.contains("rswPath") && input["rswPath"].isString()) {
        filePath = input["rswPath"].toString().toUtf8();
        qDebug("rswPath=%s", qPrintable(filePath));
    }
    if (input.contains("layerName") && input["layerName"].isString()) {
        layerName = input["layerName"].toString().toLatin1();
        qDebug("layerName=%s", qPrintable(layerName));
    }

    filePath = filePath.replace("\\","/")
                     .replace("e:/common","/media/sf_common");

    try {
      try {
            HmapRecord* hmapRecord = NULL;
            HMAP hmap = 0;
            pthread_mutex_init(&g_mutex_filePath_hmap, NULL);
            if (g_filePath_hmap_map.contains(filePath)){
                hmapRecord = g_filePath_hmap_map[filePath];
                hmap = hmapRecord->getHmap();
            }
            pthread_mutex_destroy(&g_mutex_filePath_hmap);
            if (hmapRecord == NULL) {
                if (!QFile::exists(filePath)) return;
                hmap = map->OpenData(qPrintable(filePath), GENERIC_READ);
                if (hmap == 0){
                    throw new MyException(QString("Ошибка при открытии файла %1").arg(QString(filePath)));
                }
                hmapRecord = new HmapRecord(hmap);
                pthread_mutex_init(&g_mutex_filePath_hmap, NULL);
                g_filePath_hmap_map[filePath] = hmapRecord;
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

            long int rstCount = map->GetRstCount(hmap);
            if (rstCount > 0) {
                if (map->CheckExistenceRstLocation(hmap, 1)) {
                    saveLayerInfo(hmap, layerName, filePath, false

                                  );
                }
            }

            g_mutex_hmap.lock();
            g_buisyHmaps.remove(hmap);
            g_hmapIsNotBuisy.wakeOne();
            g_mutex_hmap.unlock();

            const char* filePath_s = filePath.constData();
            char filePath_c[strlen(filePath_s) + 1];
            strcpy(filePath_c, filePath_s);

            QByteArray empty;
            QPair<QByteArray, QByteArray> key = qMakePair(layerName, empty);
            pthread_mutex_init(&g_mutex_layers, NULL);
            bool foundLayer = g_layer_filepath_map.contains(key);
            if (!foundLayer) {
                // сохраняем имя слоя в кэше слоев, доступных для данной сессии
                g_layer_filepath_map.insert(key, new FilePathRecord(filePath, empty));
            }
            pthread_mutex_destroy(&g_mutex_layers);

            outputBody.append("{\n");
            outputBody.append("  \"layerName\": \"").append(layerName).append("\",\n");
            outputBody.append("  \"rswPath\": \"").append(filePath).append("\"\n");
            outputBody.append("\n}");
            return;
         } catch (MyException myException) {
               throw MyException(myException);
         } catch (const char* message) {
               throw MyException(message);
         } catch (...) {
               throw MyException("prepareRsw  Unknown exception");
         }
       } catch(MyException myException) {
            buildErrorMessage(myException.d, outputBody);
           return;
       }
       outputBody.append("{}");
}

void SxfController::prepareMtw(const QJsonObject &input, QByteArray &outputBody){
    QByteArray filePath;
    QByteArray layerName;
    if (input.contains("mtwPath") && input["mtwPath"].isString()) {
        filePath = input["mtwPath"].toString().toUtf8();
        qDebug("mtwPath=%s", qPrintable(filePath));
    }
    if (input.contains("layerName") && input["layerName"].isString()) {
        layerName = input["layerName"].toString().toLatin1();
        qDebug("layerName=%s", qPrintable(layerName));
    }

    filePath = filePath.replace("\\","/")
                     .replace("e:/common","/media/sf_common");

    try {
      try {
            HmapRecord* hmapRecord = NULL;
            HMAP hmap = 0;
            pthread_mutex_init(&g_mutex_filePath_hmap, NULL);
            if (g_filePath_hmap_map.contains(filePath)){
                hmapRecord = g_filePath_hmap_map[filePath];
                hmap = hmapRecord->getHmap();
            }
            pthread_mutex_destroy(&g_mutex_filePath_hmap);
            if (hmapRecord == NULL) {
                if (!QFile::exists(filePath)) return;
                hmap = map->OpenData(qPrintable(filePath), GENERIC_READ);
                if (hmap == 0){
                    throw new MyException(QString("Ошибка при открытии файла %1").arg(QString(filePath)));
                }
                hmapRecord = new HmapRecord(hmap);
                pthread_mutex_init(&g_mutex_filePath_hmap, NULL);
                g_filePath_hmap_map[filePath] = hmapRecord;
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

            long int mtrCount = map->GetRstCount(hmap);

            g_mutex_hmap.lock();
            g_buisyHmaps.remove(hmap);
            g_hmapIsNotBuisy.wakeOne();
            g_mutex_hmap.unlock();


            const char* filePath_s = filePath.constData();
            char filePath_c[strlen(filePath_s) + 1];
            strcpy(filePath_c, filePath_s);

            QByteArray empty;
            QPair<QByteArray, QByteArray> key = qMakePair(layerName, empty);
            pthread_mutex_init(&g_mutex_layers, NULL);
            bool foundLayer = g_layer_filepath_map.contains(key);
            if (!foundLayer) {
                // сохраняем имя слоя в кэше слоев, доступных для данной сессии
                g_layer_filepath_map.insert(key, new FilePathRecord(filePath, empty));
            }
            pthread_mutex_destroy(&g_mutex_layers);

            outputBody.append("{\n");
            outputBody.append("  \"layerName\": \"").append(layerName).append("\",\n");
            outputBody.append("  \"mtwPath\": \"").append(filePath).append("\"\n");
            outputBody.append("\n}");
            return;
         } catch (MyException myException) {
               throw MyException(myException);
         } catch (const char* message) {
               throw MyException(message);
         } catch (...) {
               throw MyException("prepareMtw  Unknown exception");
         }
       } catch(MyException myException) {
            buildErrorMessage(myException.d, outputBody);
           return;
       }
       outputBody.append("{}");
}

void SxfController::mapToMtw(const QJsonObject &input, QByteArray &outputBody){
    QByteArray baseLayerName;
    QByteArray baseFilePath;
    QByteArray filterFilePath;
    QByteArray mtwPath;
    QByteArray layerName;
    QByteArray frame;
    QByteArray projCode;

    if (input.contains("baseLayerName") && input["baseLayerName"].isString()) {
        baseLayerName = input["baseLayerName"].toString().toUtf8();
        qDebug("baseLayerName=%s", qPrintable(baseLayerName));
    }
    if (input.contains("baseFilePath") && input["baseFilePath"].isString()) {
        baseFilePath = input["baseFilePath"].toString().toUtf8();
        qDebug("baseFilePath=%s", qPrintable(baseFilePath));
    }
    if (input.contains("filterFilePath") && input["filterFilePath"].isString()) {
        filterFilePath = input["filterFilePath"].toString().toUtf8();
        qDebug("filterFilePath=%s", qPrintable(filterFilePath));
    }
    if (input.contains("mtwPath") && input["mtwPath"].isString()) {
        mtwPath = input["mtwPath"].toString().toUtf8();
        qDebug("mtwPath=%s", qPrintable(mtwPath));
    }
    if (input.contains("layerName") && input["layerName"].isString()) {
        layerName = input["layerName"].toString().toLatin1();
        qDebug("layerName=%s", qPrintable(layerName));
    }
    if (input.contains("frame") && input["frame"].isString()) {
        frame = input["frame"].toString().toLatin1();
        qDebug("frame=%s", qPrintable(frame));
    }
    if (input.contains("projCode") && input["projCode"].isString()) {
        projCode = input["projCode"].toString().toLatin1();
        qDebug("projCode=%s", qPrintable(projCode));
    }

    BUILDMTW buildMtw;   //  ПАРАМЕТРЫ СОЗДАНИЯ МАТРИЦЫ ВЫСОТ
    memset(&buildMtw, 0, sizeof (BUILDMTW));
    buildMtw.StructSize = sizeof (BUILDMTW);     // Размер данной структуры :
    if (input.contains("beginX") && input["beginX"].isDouble()) {
        buildMtw.BeginX = input["beginX"].toDouble();
        qDebug("beginX=%f0.2", buildMtw.BeginX);
    }
    if (input.contains("beginY") && input["beginY"].isDouble()) {
        buildMtw.BeginY = input["beginY"].toDouble();
        qDebug("beginY=%f0.2", buildMtw.BeginY);
    }
      if (input.contains("width") && input["width"].isDouble()) {
        buildMtw.Width = input["width"].toDouble();
        qDebug("width=%f0.2", buildMtw.Width);
    }
      if (input.contains("height") && input["height"].isDouble()) {
        buildMtw.Height = input["height"].toDouble();
        qDebug("height=%f0.2", buildMtw.Height);
    }
      if (input.contains("elemSizeMeters") && input["elemSizeMeters"].isDouble()) {
        buildMtw.ElemSizeMeters = input["elemSizeMeters"].toDouble();
        qDebug("elemSizeMeters=%f0.2", buildMtw.ElemSizeMeters);
    }
    if (input.contains("elemSizeBytes") && input["elemSizeBytes"].isDouble()) {
        buildMtw.ElemSizeBytes = input["elemSizeBytes"].toInt();
        qDebug("elemSizeBytes=%ld", buildMtw.ElemSizeBytes);
    }
    if (input.contains("unit") && input["unit"].isDouble()) {
        buildMtw.Unit = input["unit"].toInt(); // Eдиница измерения высоты
        // (0 - метры, 1 - дециметры,
        //  2 - сантиметры, 3 - миллиметры )
        qDebug("unit=%ld", buildMtw.Unit);
    }
    if (input.contains("reliefType") && input["reliefType"].isDouble()) {
        buildMtw.ReliefType = input["reliefType"].toInt();
        qDebug("reliefType=%ld", buildMtw.ReliefType);
    }
    if (input.contains("scale") && input["scale"].isDouble()) {
        buildMtw.Scale = input["scale"].toInt();
        qDebug("scale=%ld", buildMtw.Scale);
    }
    if (input.contains("heightSuper") && input["heightSuper"].isDouble()) {
        buildMtw.HeightSuper = input["heightSuper"].toInt();
        qDebug("heightSuper=%ld", buildMtw.HeightSuper);
    }
    if (input.contains("fastBuilding") && input["fastBuilding"].isDouble()) {
        buildMtw.FastBuilding = input["fastBuilding"].toInt();
        qDebug("fastBuilding=%ld", buildMtw.FastBuilding);
    }
    if (input.contains("method") && input["method"].isDouble()) {
        buildMtw.Method = input["method"].toInt();
        qDebug("method=%ld", buildMtw.Method);
    }
    if (input.contains("extremum") && input["extremum"].isDouble()) {
        buildMtw.Extremum = input["extremum"].toInt();
        qDebug("extremum=%ld", buildMtw.Extremum);
    }
    if (input.contains("userType") && input["userType"].isDouble()) {
        buildMtw.UserType = input["userType"].toInt();
        qDebug("userType=%ld", buildMtw.Unit);
    }
    if (input.contains("limitMatrixFrame") && input["limitMatrixFrame"].isDouble()) {
        buildMtw.LimitMatrixFrame = input["limitMatrixFrame"].toInt();
        qDebug("limitMatrixFrame=%ld", buildMtw.LimitMatrixFrame);
    }
    if (input.contains("notUse3DMetric") && input["notUse3DMetric"].isDouble()) {
        buildMtw.NotUse3DMetric = input["notUse3DMetric"].toInt();
        qDebug("notUse3DMetric=%ld", buildMtw.NotUse3DMetric);
    }
    if (input.contains("surfaceSquare3DObject") && input["surfaceSquare3DObject"].isDouble()) {
        buildMtw.SurfaceSquare3DObject = input["surfaceSquare3DObject"].toInt();
        qDebug("surfaceSquare3DObject=%ld", buildMtw.SurfaceSquare3DObject);
    }


    try {
      try {
         if (baseFilePath.isEmpty()) {
           throw MyException("baseFilePath not defined");
         }

         baseFilePath = baseFilePath.replace("\\","/")
                          .replace("e:/common","/media/sf_common");
         filterFilePath = filterFilePath.replace("\\","/")
                          .replace("e:/common","/media/sf_common");
         mtwPath = mtwPath.replace("\\","/")
                          .replace("e:/common","/media/sf_common");

         QFileInfo fi1(mtwPath);
         QDir mtwDir = fi1.absoluteDir();
         if (!mtwDir.exists()) {
             mtwDir.mkpath(fi1.absolutePath());
         }
         if (layerName.isEmpty()) {
             QFileInfo fi(baseFilePath);
             layerName.append(fi.baseName());
         }

         QByteArray baseFilePath1;
         if (!baseFilePath1.contains("_original.")) {
             QFileInfo fi(baseFilePath);
             QString path =fi.absolutePath();
             QString fileName = fi.fileName();
             baseFilePath1.append(path);
             baseFilePath1.append("_original");
             baseFilePath1.append("/");
             baseFilePath1.append(fileName);
         } else {
             baseFilePath1 = baseFilePath;
         }
         QByteArray baseLayerName1 = baseLayerName;
         if (!baseLayerName1.contains(":original_")){
             baseLayerName1 = baseLayerName1.replace(":",":original_");
         }

         long int epsg = 0;
         HeightMatrixBuilder::mapToMtw(baseFilePath1, filterFilePath, mtwPath, &buildMtw, epsg);
         copyLayerInfo(baseLayerName1, layerName, epsg);

         QByteArray empty;
         QPair<QByteArray, QByteArray> key = qMakePair(layerName, empty);
         pthread_mutex_init(&g_mutex_layers, NULL);
         bool foundLayer = g_layer_filepath_map.contains(key);
         if (!foundLayer) {
             // сохраняем имя слоя в кэше слоев, доступных для данной сессии
             g_layer_filepath_map.insert(key, new FilePathRecord(mtwPath, empty));
         }
         pthread_mutex_destroy(&g_mutex_layers);

         outputBody.append("{\n");
         outputBody.append("  \"layerName\": \"").append(layerName).append("\",\n");
         outputBody.append("  \"mtwPath\": \"").append(mtwPath).append("\"\n");
         outputBody.append("\n}");
         return;
      } catch (MyException myException) {
            throw MyException(myException);
      } catch (const char* message) {
            throw MyException(message);
      } catch (...) {
            throw MyException("mapToMtw  Unknown exception");
      }
    } catch(MyException myException) {
         buildErrorMessage(myException.d, outputBody);
        return;
    }
    outputBody.append("{}");
}

