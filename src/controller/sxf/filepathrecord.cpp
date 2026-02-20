#include "filepathrecord.h"

FilePathRecord::FilePathRecord(QByteArray &filePath, QByteArray &sourceFilePath){
    this->filePath = filePath;
    this->sourceFilePath = sourceFilePath;
    lastUseDateTime = QDateTime::currentDateTime();
}

FilePathRecord::~FilePathRecord(){
}

QByteArray FilePathRecord::getFilePath(){
    lastUseDateTime = QDateTime::currentDateTime();
    return filePath;
}

QByteArray FilePathRecord::getSourceFilePath(){
    lastUseDateTime = QDateTime::currentDateTime();
    return sourceFilePath;
}
