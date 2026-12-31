#include "../game/touch_driver.h"

/* A reading in pixels, kept on the screen. Without a calibration the reading stays as it is. */
void TP_GetCalibratedPoint(TouchSample *result, const TouchSample *raw) {
    if (gTpWork.calibrated == 0) {
        *result = *raw;
        return;
    }
    {
        TpCalibration *calibration = &gTpWork.calibration;

        result->touch = raw->touch;
        result->validity = raw->validity;
        if (raw->touch == 0) {
            result->x = 0;
            result->y = 0;
            return;
        }
        result->x = (((long long)((unsigned short)raw->x * 4) - calibration->x.origin) *
                     calibration->x.scale) >> 22;
        if (result->x < 0) {
            result->x = 0;
        } else if (result->x > 255) {
            result->x = 255;
        }
        result->y = (((long long)((unsigned short)raw->y * 4) - calibration->y.origin) *
                     calibration->y.scale) >> 22;
        if (result->y < 0) {
            result->y = 0;
        } else if (result->y > 191) {
            result->y = 191;
        }
    }
}
