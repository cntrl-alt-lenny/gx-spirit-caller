#include "ov004_wifi.h"

typedef struct {
    void *background;
    Sprite *cursor;
} NameEntry;

extern NameEntry *data_ov004_02293bb8;

extern void func_ov004_021ee96c(void);

void func_ov004_021ee05c(void) {
    if (func_ov004_021fa81c()) {
        return;
    }
    data_ov004_02293bb8->cursor->attr01 &= 0xc1fffcff;
    func_ov004_021e7958(func_ov004_021ee96c);
}
