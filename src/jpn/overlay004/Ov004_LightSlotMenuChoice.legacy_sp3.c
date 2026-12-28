#include "ov004_wifi.h"
#include "ov004_setup_tables.h"

extern signed char gOv004_SlotMenuItem;
extern void *gOv004_SlotMenuLitPalettes;

void Ov004_LightSlotMenuChoice(void) {
    UiPaletteTable t = gOv004_SlotMenuPalettes;
    int slot = t.v[gOv004_SlotMenuItem];

    Ov004_LoadPalette(gOv004_SlotMenuLitPalettes, slot, slot);
}
