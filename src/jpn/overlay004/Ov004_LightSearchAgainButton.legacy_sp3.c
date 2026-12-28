#include "ov004_wifi.h"
#include "ov004_setup_tables.h"

void Ov004_LightSearchAgainButton(void) {
    UiPaletteIndex b = gOv004_SearchAgainPalette.palette;
    Ov004_LoadPalette(gOv004_AccessPoints->litPalettes, b.value, b.value);
}
