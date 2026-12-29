#include "../../game/network_tables.h"

const char gDwcBmZeroAddress[4] = { 0 };
const unsigned char gDwcAuthWifiByteOrder[] = { 1, 2, 0, 4, 3, 5, 6, 7 };
const unsigned char gDwcAuthNibbleSubstitution[] = {
    5, 9, 1, 14, 12, 2, 10, 0, 11, 13, 3, 4, 8, 6, 15, 7,
};
const int gDwcMatchServerPickWeights[] = { 3, 3, 2, 2, 1, 1 };
