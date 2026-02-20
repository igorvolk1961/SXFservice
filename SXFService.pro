TARGET = SXFService
TEMPLATE = app
QT = core network xml gui
CONFIG += console

#GIS = GIS_OPERATOR
GIS = GIS_INTEGRATION

HEADERS += \
           src/include/global.h \
           src/include/myexception.h \
           src/include/sxfinfo.h \
           src/include/sxfinforecord.h \
           src/include/sxfutils.h \
           src/include/transform_crs.h \
           src/include/hmaprecord.h \
           src/include/filepathrecord.h \
           src/include/gisapi.h \
           src/include/serviceexceptionreport.h \
           src/include/try.h \
           src/requestmapper.h \
           src/controller/dumpcontroller.h \
           src/controller/sxfcontroller.h \
           src/controller/wmscontroller.h \
           src/controller/sxf/sxftomapconverter.h \
           src/controller/sxf/sxfloader/sxfLoader.h \
           src/controller/sxf/sxfloader/mapLoader.h \
           src/controller/sxf/sxfloader/gauss_kruger.h \
           src/controller/sxf/sxfloader/MapHead.h \
           src/controller/sxf/sxfloader/SheetDescriptor.h \
           src/controller/sxf/sxfloader/sxf3.h \
           src/controller/sxf/sxfloader/sxf4.h \
           src/controller/wms/layeraccesschecker.h \
           src/controller/wms/wms_getcapabilities_controller.h \
           src/controller/wms/wms_getcapabilities_operation.h \
           src/controller/wms/wms_getmap_controller.h \
           src/controller/wms/wms_getmap_opertaion.h \
           src/controller/wms/wms_getfeatureinfo_controller.h \
           src/gis_proxy/gis_func.h \
           src/gis_proxy/mapimpl.h \
           src/gis_proxy/igislib.h \
    src/controller/sxf/heightmatrixbuilder.h \
    src/controller/sxf/sxfloader/meteosymbols.h

#           src/controller/fileuploadcontroller.h \
#           src/controller/sessioncontroller.h

SOURCES += \
           src/main.cpp \
           src/common/global.cpp \
           src/common/myexception.cpp \
           src/common/try.cpp \
           src/common/serviceexceptionreport.cpp \
           src/requestmapper.cpp \
           src/gis_proxy/mapimpl.cpp \
           src/controller/dumpcontroller.cpp \
           src/controller/sxfcontroller.cpp \
           src/controller/wmscontroller.cpp \
           src/controller/sxf/sxfinfo.cpp \
           src/controller/sxf/sxftomapconverter.cpp \
           src/controller/sxf/sxfinforecord.cpp \
           src/controller/sxf/hmaprecord.cpp \
           src/controller/sxf/filepathrecord.cpp \
           src/controller/sxf/sxfloader/sxfLoader.cpp \
           src/controller/sxf/sxfloader/mapLoader.cpp \
           src/controller/sxf/sxfloader/gauss_kruger.cpp \
           src/controller/sxf/sxfloader/sxfutils.cpp \
           src/controller/sxf/sxfloader/transform_crs.cpp \
           src/controller/wms/wms_getcapabilities_controller.cpp \
           src/controller/wms/wms_getcapabilities_operation.cpp \
           src/controller/wms/wms_getmap_controller.cpp \
           src/controller/wms/wms_getmap_opertaion.cpp \
           src/controller/wms/wms_getfeatureinfo_controller.cpp \
           src/controller/wms/layeraccesschecker.cpp \
    src/controller/sxf/heightmatrixbuilder.cpp \
    src/controller/sxf/sxfloader/meteosymbols.cpp

#           src/controller/fileuploadcontroller.cpp \
#           src/controller/sessioncontroller.cpp

INCLUDEPATH += . \
           src/include \
           src/gis_proxy

equals(GIS, GIS_OPERATOR){
   INCLUDEPATH += /usr/local/GISCore-operator12/include
   LIBS += -L/usr/local/GISCore-operator12/lib -lmapacces -lmapvecex
   DEFINES += GIS_OPERATOR
   DEFINES += GIS_LIB=/usr/local/GISCore-operator12/lib
}
equals(GIS, GIS_INTEGRATION){
   INCLUDEPATH += /usr/local/GISCore-9.20.0/include
   LIBS += -L/usr/local/GISCore/lib -lmapacces -lmapvecex -lfreetype
}
   LIBS += -lcurl

OTHER_FILES += etc/SXFService.ini.example

#---------------------------------------------------------------------------------------
# The following lines include the sources of the QtWebAppLib library
#---------------------------------------------------------------------------------------

include(../QtWebApp/logging/logging.pri)
include(../QtWebApp/httpserver/httpserver.pri)
# include(../QtWebApp/templateengine/templateengine.pri)
# Not used: include(../QtWebApp/qtservice/qtservice.pri)

#---------------------------------------------------------------------------------------


win32:QMAKE_CXXFLAGS += -std=c++0x -U__STRICT_ANSI__

#DEFINES += HIDEMAXMIN
#DEFINES += IGIS_LATE_LINK

DESTDIR = ./bin
OBJECTS_DIR = ./obj
MOC_DIR = ./moc

DISTFILES += \
    data/bin/SXFService.sh \
    data/bin/sxfserviced \
    data/bin/sxfserviced.service



