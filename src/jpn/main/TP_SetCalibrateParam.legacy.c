#include "../game/touch_calibration.h"
#include <nitro/os_irq.h>

typedef struct {
    unsigned int lo, hi;
} Divisor;

typedef struct {
    char pad[0x18];
    int x, dx, qx, y, dy, qy;
    unsigned short enabled;
} State;

extern State gTpWork;

void TP_SetCalibrateParam(TouchCalibration *p) {
    int state;
    int dx, dy;

    if (p == 0) {
        gTpWork.enabled = 0;
        return;
    }
    state = OS_DisableIrq();
    dx = p->dx;
    if (dx != 0) {
        *(volatile unsigned short *)0x04000280 = 0;
        *(volatile unsigned int *)0x04000290 = 0x10000000;
        *(volatile unsigned long long *)0x04000298 = (unsigned int)dx;
        gTpWork.x = p->x;
        gTpWork.dx = p->dx;
        while (*(volatile unsigned short *)0x04000280 & 0x8000) {
        }
        gTpWork.qx = *(volatile int *)0x040002a0;
    } else {
        gTpWork.x = 0;
        gTpWork.dx = 0;
        gTpWork.qx = 0;
    }
    dy = p->dy;
    if (dy != 0) {
        *(volatile unsigned short *)0x04000280 = 0;
        *(volatile unsigned int *)0x04000290 = 0x10000000;
        *(volatile unsigned long long *)0x04000298 = (unsigned int)dy;
        gTpWork.y = p->y;
        gTpWork.dy = p->dy;
        while (*(volatile unsigned short *)0x04000280 & 0x8000) {
        }
        gTpWork.qy = *(volatile int *)0x040002a0;
    } else {
        gTpWork.y = 0;
        gTpWork.dy = 0;
        gTpWork.qy = 0;
    }
    OS_RestoreIrq(state);
    gTpWork.enabled = 1;
}
