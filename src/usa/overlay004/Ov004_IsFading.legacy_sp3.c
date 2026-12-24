#include "ov004_wifi.h"

int Ov004_IsFading(int display) {
    UiFade *fade;

    if (display == UI_TOP) {
        fade = &gOv004_Fades->fades[0];
    } else {
        fade = &gOv004_Fades->fades[1];
    }
    return fade->running;
}
