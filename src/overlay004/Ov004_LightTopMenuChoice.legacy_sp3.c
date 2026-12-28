#include "ov004_wifi.h"
#include "ov004_setup_tables.h"

extern u8 gOv004_TopMenuChoice;
extern void *gOv004_TopMenuLitPalettes;

void Ov004_LightTopMenuChoice(void) {
    UiPalettePair tbl = gOv004_TopMenuPalettes.palettes;
    int slot = tbl.v[gOv004_TopMenuChoice];
    Ov004_LoadPalette(gOv004_TopMenuLitPalettes, slot, slot);
}
