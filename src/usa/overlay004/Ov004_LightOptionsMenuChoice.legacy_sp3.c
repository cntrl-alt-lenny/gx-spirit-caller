#include "ov004_wifi.h"

extern u8 gOv004_OptionsMenuChoice;
extern void *gOv004_OptionsMenuLitPalettes;
extern u8 gOv004_OptionsMenuPalettes[];

void Ov004_LightOptionsMenuChoice(void) {
    int slot = gOv004_OptionsMenuPalettes[gOv004_OptionsMenuChoice];

    Ov004_LoadPalette(gOv004_OptionsMenuLitPalettes, slot, slot);
}
