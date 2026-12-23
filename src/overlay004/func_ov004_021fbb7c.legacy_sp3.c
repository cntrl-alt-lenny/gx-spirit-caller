#include "ov004_wifi.h"

typedef struct {
    char pad[0x810];
    unsigned short stride;
} Grid;

typedef struct {
    unsigned short row;
    unsigned short mask;
    char data[1];
} Entry;

extern int func_0209f904(Grid *g, Entry *e, int bits);

void *func_ov004_021fbb7c(int bits)
{
    return (void *)func_0209f904((Grid *)data_ov004_02293c68->dataSharing.data, (Entry *)data_ov004_02293c68->dataSet, bits);
}
