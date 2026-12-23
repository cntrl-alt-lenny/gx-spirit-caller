#include "ov004_wifi.h"

typedef struct {
    unsigned char v[4];
} Table4;

extern Table4 data_ov004_02209544;
extern signed char data_ov004_0229399c;
extern void *data_ov004_022939a4;

void func_ov004_021f4eb8(void) {
    Table4 t = data_ov004_02209544;
    int slot = t.v[data_ov004_0229399c];

    func_ov004_021f6f18(data_ov004_022939a4, slot, slot);
}
