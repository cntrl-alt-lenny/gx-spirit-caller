#include "../game/dwc_session.h"
#include <nitro/math_crc.h>

int DWC_CheckUserData(DwcUserData *p) {
    unsigned int table[256];
    int crc;

    MATHi_CRC32InitTableRev(table, 0xedb88320);
    crc = MATH_CalcCRC32(table, p, 0x3c);
    return crc == p->crc;
}
