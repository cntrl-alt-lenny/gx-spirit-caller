#include "ov004_wifi.h"

typedef struct {
    u8 v[4];
} Table4;

extern Table4 gOv004_SlotMenuPalettes;
extern signed char gOv004_SlotMenuItem;
extern void *gOv004_SlotMenuLitPalettes;

void Ov004_LightSlotMenuChoice(void) {
    Table4 t = gOv004_SlotMenuPalettes;
    int slot = t.v[gOv004_SlotMenuItem];

    Ov004_LoadPalette(gOv004_SlotMenuLitPalettes, slot, slot);
}
