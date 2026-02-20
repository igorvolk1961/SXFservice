#ifndef HEIGHTMATRIXBUILDER_H
#define HEIGHTMATRIXBUILDER_H

#include "maptype.h"
#include <QByteArray>

class HeightMatrixBuilder {
public:
    void static mapToMtw(const QByteArray &baseFilePath,
                         const QByteArray &filterFilePath,
                         const QByteArray &mtwPath,
                         BUILDMTW* buildMtw,
                         long int &epsg);
};

#endif // HEIGHTMATRIXBUILDER_H
