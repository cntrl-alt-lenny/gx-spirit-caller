#include "ov004_wifi.h"

extern u8 gOv004_OptionsMenuChoice;
extern void *gOv004_OptionsMenuLitPalettes;

void Ov004_LightOptionsMenuChoice(void) {
    int slot = gOv004_OptionsMenuPalettes.values[gOv004_OptionsMenuChoice];

    Ov004_LoadPalette(gOv004_OptionsMenuLitPalettes, slot, slot);
}
