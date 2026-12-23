#include "ov004_wifi.h"

typedef struct {
    unsigned char v[2];
} Pair;

extern Pair data_ov004_02209194;
extern unsigned char data_ov004_02293900;
extern void *data_ov004_02293904;

void func_ov004_021e8784(void) {
    Pair tbl = data_ov004_02209194;
    int slot = tbl.v[data_ov004_02293900];
    func_ov004_021f6f18(data_ov004_02293904, slot, slot);
}
