#include "../game/ov004_setup_state.h"
#include "ov004_wifi.h"

void Ov004_LightOptionsMenuChoice(void) {
    int slot = gOv004_OptionsMenuPalettes.values[gOv004_OptionsMenuChoice];

    Ov004_LoadPalette(gOv004_OptionsMenuLitPalettes, slot, slot);
}
