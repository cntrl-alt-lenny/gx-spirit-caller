#ifndef GAME_TOUCH_CALIBRATION_H_
#define GAME_TOUCH_CALIBRATION_H_

typedef struct TouchCalibration {
    short x, y, dx, dy;
} TouchCalibration;

int TP_GetUserInfo(TouchCalibration *out);
void TP_SetCalibrateParam(TouchCalibration *p);

#endif
