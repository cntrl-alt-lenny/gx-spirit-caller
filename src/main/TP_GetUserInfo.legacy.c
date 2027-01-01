#include "game/console_settings.h"
#include "game/shared_work.h"
#include "game/touch_panel.h"
#include "game/touch_calibration.h"

/* Gives the calibration of the touch screen from the two points in the console's settings; all 0 if
 * the points are missing or of no use. Returns 1 in both cases. */
int TP_GetUserInfo(TouchCalibration *out) {
    ConsoleSettings *settings = CONSOLE_SETTINGS;
    unsigned short rawX1 = settings->rawX1;
    unsigned short rawY1 = settings->rawY1;
    unsigned char screenX1 = settings->screenX1;
    unsigned short rawX2;
    unsigned short rawY2;
    unsigned char screenY1;
    unsigned char screenX2;
    unsigned char screenY2;

    screenY1 = settings->screenY1;
    rawX2 = settings->rawX2;
    rawY2 = settings->rawY2;
    screenX2 = settings->screenX2;
    screenY2 = settings->screenY2;
    if ((rawX1 == 0 && rawX2 == 0 && rawY1 == 0 && rawY2 == 0) ||
        TP_CalcCalibrateParam(out, rawX1, rawY1, screenX1, screenY1, rawX2, rawY2, screenX2,
            screenY2) != 0) {
        out->x = 0;
        out->y = 0;
        out->dx = 0;
        out->dy = 0;
        return 1;
    }
    return 1;
}
