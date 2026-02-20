#include "hmaprecord.h"
#include "igislib.h"
#include "global.h"

HmapRecord::HmapRecord(HMAP hmap){
    this->hmap = hmap;
    lastUseDateTime = QDateTime::currentDateTime();
}

HmapRecord::~HmapRecord(){
  map->CloseMap(hmap);
}

HMAP HmapRecord::getHmap(){
    lastUseDateTime = QDateTime::currentDateTime();
    return hmap;
}
