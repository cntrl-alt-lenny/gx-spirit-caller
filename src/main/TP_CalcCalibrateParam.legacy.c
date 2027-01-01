#include "game/hw_registers.h"
#include "game/touch_panel.h"
#include <nitro/os_irq.h>

#include "game/touch_calibration.h"

/* Works out scale and origin of the touch screen from two points, each given as it reads and in
 * pixels. The origin is in quarters of a unit, the scale in quarters of a unit per 64 pixels.
 * Returns 1 if the points are of no use, else 0. The hardware divider does the two divisions. */
int TP_CalcCalibrateParam(TouchCalibration *calibration, unsigned short rawX1, unsigned short rawY1,
    unsigned short screenX1, unsigned short screenY1, unsigned short rawX2, unsigned short rawY2,
    unsigned short screenX2, unsigned short screenY2) {
    int irq, dx, dy, offsetX, offsetY, scaledDeltaX, deltaY, screenDeltaX, screenDeltaY;

    if (rawX1 >= 0x1000 || rawY1 >= 0x1000 || rawX2 >= 0x1000 || rawY2 >= 0x1000) {
        return 1;
    }
    if (screenX1 >= 0x100 || screenX2 >= 0x100 || screenY1 >= 0xc0 || screenY2 >= 0xc0) {
        return 1;
    }
    if (screenX1 == screenX2 || screenY1 == screenY2 || rawX1 == rawX2 || rawY1 == rawY2) {
        return 1;
    }
    irq = OS_DisableIrq();
    scaledDeltaX = (rawX1 - rawX2) << 8;
    screenDeltaX = screenX1 - screenX2;
    REG_DIVCNT = 0;
    *(volatile int *)REG_ADDR_DIV_NUMER = scaledDeltaX;
    REG_DIV_DENOM = (unsigned int)screenDeltaX;
    deltaY = rawY1 - rawY2;
    screenDeltaY = screenY1 - screenY2;
    while (REG_DIVCNT & DIVCNT_BUSY) {
    }
    dx = *(volatile int *)REG_ADDR_DIV_RESULT;
    REG_DIVCNT = 0;
    *(volatile int *)REG_ADDR_DIV_NUMER = deltaY << 8;
    REG_DIV_DENOM = (unsigned int)screenDeltaY;
    if (dx >= 0x8000 || dx < -0x8000) {
        OS_RestoreIrq(irq);
        return 1;
    }
    calibration->dx = dx;
    offsetX = (((rawX1 + rawX2) << 8) - calibration->dx * (screenX1 + screenX2)) << 9 >> 16;
    if (offsetX >= 0x8000 || offsetX < -0x8000) {
        OS_RestoreIrq(irq);
        return 1;
    }
    calibration->x = offsetX;
    while (REG_DIVCNT & DIVCNT_BUSY) {
    }
    dy = *(volatile int *)REG_ADDR_DIV_RESULT;
    OS_RestoreIrq(irq);
    if (dy >= 0x8000 || dy < -0x8000) {
        return 1;
    }
    calibration->dy = dy;
    offsetY = (short)((((rawY1 + rawY2) << 8) - calibration->dy * (screenY1 + screenY2)) >> 7);
    if (offsetY >= 0x8000 || offsetY < -0x8000) {
        return 1;
    }
    calibration->y = offsetY;
    return 0;
}
