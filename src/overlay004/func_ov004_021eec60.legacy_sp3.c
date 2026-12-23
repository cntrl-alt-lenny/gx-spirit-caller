#include "ov004_wifi.h"

typedef struct {
    void *background;
    Sprite *cursor;
} EntryWork;

extern EntryWork *data_ov004_02293bbc;

extern void func_ov004_021ef714(void);

void func_ov004_021eec60(void) {
    if (func_ov004_021fa81c()) {
        return;
    }
    data_ov004_02293bbc->cursor->attr01 &= 0xc1fffcff;
    func_ov004_021e7958(func_ov004_021ef714);
}
