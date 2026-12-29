#include "../game/ov004_setup_state.h"
#include "ov004_wifi.h"
#include "ov004_setup_tables.h"

void Ov004_LightTopMenuChoice(void) {
    UiPalettePair tbl = gOv004_TopMenuPalettes.palettes;
    int slot = tbl.v[gOv004_TopMenuChoice];
    Ov004_LoadPalette(gOv004_TopMenuLitPalettes, slot, slot);
}
