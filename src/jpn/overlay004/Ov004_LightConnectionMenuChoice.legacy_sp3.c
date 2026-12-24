#include "ov004_wifi.h"

typedef struct {
    u8 v[4];
} Table;

extern const Table gOv004_ConnectionMenuPalettes;
extern const Table gOv004_ConnectionStatusPalettes;

void Ov004_LightConnectionMenuChoice(void) {
    Table a = gOv004_ConnectionMenuPalettes;
    Table b = gOv004_ConnectionStatusPalettes;
    int n;

    if (gOv004_ConnectionMenuItem > 3) {
        return;
    }
    Ov004_LoadPalette(gOv004_ConnectionMenu->litPalettes, a.v[gOv004_ConnectionMenuItem],
                      a.v[gOv004_ConnectionMenuItem]);
    if (gOv004_ConnectionMenuItem == 3) {
        return;
    }
    n = Ov004_GetSlotStatus(gOv004_ConnectionMenuItem);
    if (n > 2) {
        n = 3;
    }
    Ov004_SetSpritePalette(gOv004_ConnectionMenu->slots[gOv004_ConnectionMenuItem], UI_WHOLE_SPRITE,
                           0, b.v[n]);
}
