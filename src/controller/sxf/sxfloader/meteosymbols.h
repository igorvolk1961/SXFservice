#ifndef METEOSYMBOLS_H
#define METEOSYMBOLS_H

#include "maptype.h"

int getMeteoSymbolExcode(int type, char c);

char* substituteMeteoSymbols(const char* source, HRSC hrsc);

#endif // METEOSYMBOLS_H
