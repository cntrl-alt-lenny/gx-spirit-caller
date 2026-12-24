#include "ov004_wifi.h"

struct Byte {
    u8 value;
};

extern struct Byte gOv004_SearchAgainPalette;

void Ov004_LightSearchAgainButton(void) {
    struct Byte b = gOv004_SearchAgainPalette;
    Ov004_LoadPalette(gOv004_AccessPoints->litPalettes, b.value, b.value);
}
