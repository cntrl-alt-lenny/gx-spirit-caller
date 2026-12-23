#include "ov004_wifi.h"

typedef struct {
    unsigned char v[2];
} Pair;

extern Pair data_ov004_022093f4;
extern unsigned char data_ov004_02293b60;
extern void *data_ov004_02293b64;

void func_ov004_021e8998(void) {
    Pair tbl = data_ov004_022093f4;
    int slot = tbl.v[data_ov004_02293b60];
    func_ov004_021f7178(data_ov004_02293b64, slot, slot);
}
