#include "game/console_settings.h"
#include "../game/touch_panel.h"
#include "../game/touch_calibration.h"

int TP_GetUserInfo(TouchCalibration *out) {
    ConsoleSettings *hdr = (ConsoleSettings *)0x027ffc80;
    unsigned short rawX1 = hdr->rawX1;
    unsigned short rawY1 = hdr->rawY1;
    unsigned char screenX1 = hdr->screenX1;
    unsigned short rawX2;
    unsigned short rawY2;
    unsigned char screenY1;
    unsigned char screenX2;
    unsigned char screenY2;

    screenY1 = hdr->screenY1;
    rawX2 = hdr->rawX2;
    rawY2 = hdr->rawY2;
    screenX2 = hdr->screenX2;
    screenY2 = hdr->screenY2;
    if ((rawX1 == 0 && rawX2 == 0 && rawY1 == 0 && rawY2 == 0) || TP_CalcCalibrateParam(out, rawX1, rawY1, screenX1, screenY1, rawX2, rawY2, screenX2,
        screenY2) != 0) {
        out->x = 0;
        out->y = 0;
        out->dx = 0;
        out->dy = 0;
        return 1;
    }
    return 1;
}
