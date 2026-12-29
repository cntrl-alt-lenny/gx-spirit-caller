#include "../game/datagrams.h"

unsigned int Gt2_ReadBigEndian16(unsigned char *data, int offset) {
    unsigned short high = (data[offset] << 8) & 0xff00;
    return high | data[offset + 1];
}
