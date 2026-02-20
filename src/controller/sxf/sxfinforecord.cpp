#include "sxfinforecord.h"

SxfInfoRecord::SxfInfoRecord(){
    mapreg = new MAPREGISTEREX();
    sheetreg = new LISTREGISTER();
    lastUseDateTime = QDateTime::currentDateTime();
    epsg = 3857;
}

SxfInfoRecord::~SxfInfoRecord(){
    delete mapreg;
    delete sheetreg;
}


MAPREGISTEREX* SxfInfoRecord::getMapReg(){
    return mapreg;
}


long int SxfInfoRecord::getEPSG(){
    return epsg;
}

void SxfInfoRecord::setEPSG(long int epsg){
    this->epsg = epsg;
}


LISTREGISTER* SxfInfoRecord::getSheetReg(bool update){
    if (update) {
      lastUseDateTime = QDateTime::currentDateTime();
    }
    return sheetreg;
}
