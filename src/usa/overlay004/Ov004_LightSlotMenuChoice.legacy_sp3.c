#include "../game/ov004_setup_state.h"
#include "ov004_wifi.h"
#include "ov004_setup_tables.h"

void Ov004_LightSlotMenuChoice(void) {
    UiPaletteTable t = gOv004_SlotMenuPalettes;
    int slot = t.v[gOv004_SlotMenuItem];

    Ov004_LoadPalette(gOv004_SlotMenuLitPalettes, slot, slot);
}
