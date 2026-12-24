#include "ov004_wifi.h"

typedef struct {
    u8 v[2];
} Pair;

extern Pair gOv004_TopMenuPalettes;
extern u8 gOv004_TopMenuChoice;
extern void *gOv004_TopMenuLitPalettes;

void Ov004_LightTopMenuChoice(void) {
    Pair tbl = gOv004_TopMenuPalettes;
    int slot = tbl.v[gOv004_TopMenuChoice];
    Ov004_LoadPalette(gOv004_TopMenuLitPalettes, slot, slot);
}
