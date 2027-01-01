#include "game/hw_registers.h"
#include "game/touch_driver.h"
#include <nitro/os_irq.h>

/* Sets the calibration of the touch screen; NULL switches it off. Keeps 0x10000000 / scale too, so
 * that each reading needs only a multiplication. */
void TP_SetCalibrateParam(TouchCalibration *p) {
    int irq;
    int dx, dy;

    if (p == 0) {
        gTpWork.calibrated = 0;
        return;
    }
    irq = OS_DisableIrq();
    dx = p->dx;
    if (dx != 0) {
        REG_DIVCNT = 0;
        *(volatile int *)REG_ADDR_DIV_NUMER = 0x10000000;
        REG_DIV_DENOM = (unsigned int)dx;
        gTpWork.calibration.x.origin = p->x;
        gTpWork.calibration.x.dotSize = p->dx;
        while (REG_DIVCNT & DIVCNT_BUSY) {
        }
        gTpWork.calibration.x.scale = *(volatile int *)REG_ADDR_DIV_RESULT;
    } else {
        gTpWork.calibration.x.origin = 0;
        gTpWork.calibration.x.dotSize = 0;
        gTpWork.calibration.x.scale = 0;
    }
    dy = p->dy;
    if (dy != 0) {
        REG_DIVCNT = 0;
        *(volatile int *)REG_ADDR_DIV_NUMER = 0x10000000;
        REG_DIV_DENOM = (unsigned int)dy;
        gTpWork.calibration.y.origin = p->y;
        gTpWork.calibration.y.dotSize = p->dy;
        while (REG_DIVCNT & DIVCNT_BUSY) {
        }
        gTpWork.calibration.y.scale = *(volatile int *)REG_ADDR_DIV_RESULT;
    } else {
        gTpWork.calibration.y.origin = 0;
        gTpWork.calibration.y.dotSize = 0;
        gTpWork.calibration.y.scale = 0;
    }
    OS_RestoreIrq(irq);
    gTpWork.calibrated = 1;
}
