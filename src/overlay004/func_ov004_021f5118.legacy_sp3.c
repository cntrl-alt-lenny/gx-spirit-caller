#include "ov004_wifi.h"

typedef struct {
    unsigned char v[4];
} Table4;

extern Table4 data_ov004_022097a4;
extern signed char data_ov004_02293bfc;
extern void *data_ov004_02293c04;

void func_ov004_021f5118(void) {
    Table4 t = data_ov004_022097a4;
    int slot = t.v[data_ov004_02293bfc];

    func_ov004_021f7178(data_ov004_02293c04, slot, slot);
}
