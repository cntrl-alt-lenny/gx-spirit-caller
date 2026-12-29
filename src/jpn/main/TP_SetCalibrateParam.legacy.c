#include "../game/touch_calibration.h"
#include <nitro/os_irq.h>

#include "../game/touch_panel.h"

typedef struct {
    char pad[0x18];
    TpCalibration calibration;
    unsigned short calibrated;
} State;

extern State gTpWork;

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
        *(volatile unsigned short *)0x04000280 = 0;
        *(volatile unsigned int *)0x04000290 = 0x10000000;
        *(volatile unsigned long long *)0x04000298 = (unsigned int)dx;
        gTpWork.calibration.x.origin = p->x;
        gTpWork.calibration.x.dotSize = p->dx;
        while (*(volatile unsigned short *)0x04000280 & 0x8000) {
        }
        gTpWork.calibration.x.scale = *(volatile int *)0x040002a0;
    } else {
        gTpWork.calibration.x.origin = 0;
        gTpWork.calibration.x.dotSize = 0;
        gTpWork.calibration.x.scale = 0;
    }
    dy = p->dy;
    if (dy != 0) {
        *(volatile unsigned short *)0x04000280 = 0;
        *(volatile unsigned int *)0x04000290 = 0x10000000;
        *(volatile unsigned long long *)0x04000298 = (unsigned int)dy;
        gTpWork.calibration.y.origin = p->y;
        gTpWork.calibration.y.dotSize = p->dy;
        while (*(volatile unsigned short *)0x04000280 & 0x8000) {
        }
        gTpWork.calibration.y.scale = *(volatile int *)0x040002a0;
    } else {
        gTpWork.calibration.y.origin = 0;
        gTpWork.calibration.y.dotSize = 0;
        gTpWork.calibration.y.scale = 0;
    }
    OS_RestoreIrq(irq);
    gTpWork.calibrated = 1;
}
