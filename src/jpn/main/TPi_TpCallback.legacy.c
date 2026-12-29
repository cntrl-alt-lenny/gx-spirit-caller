#include "../game/touch_panel.h"

typedef unsigned short u16;
typedef unsigned char u8;

typedef union {
    struct {
        unsigned x : 12;
        unsigned y : 12;
        unsigned touch : 1;
        unsigned valid : 2;
        unsigned pad : 5;
    } b;
    u16 h[2];
} Raw;

typedef struct {
    void (*callback)(int, int, int);
    TouchSample sample;
    unsigned short index;
    unsigned short frequency;
    TouchSample *samples;
    unsigned short count;
    unsigned short pad16;
    TpCalibration calibration;
    unsigned short calibrated;
    unsigned short status;
    unsigned short errors;
    unsigned short pendingRequests;
} State;

extern State gTpWork;
extern void OS_HaltForever(void);

void TPi_TpCallback(int unused, unsigned int value, int error) {
    u16 command = (u16)value;
    u16 op = (command & 0x7f00) >> 8;
    u16 result;

    if (error) {
        gTpWork.errors |= 1 << op;
        if (gTpWork.callback) {
            gTpWork.callback(op, 4, 0);
        }
        return;
    }
    if (op == 16) {
        Raw raw;
        TouchSample *sample;

        gTpWork.index++;
        if (gTpWork.index >= gTpWork.count) {
            gTpWork.index = 0;
        }
        sample = &gTpWork.samples[gTpWork.index];
        raw.h[0] = *(u16 *)0x027fffaa;
        raw.h[1] = *(u16 *)0x027fffac;
        sample->x = raw.b.x;
        sample->y = raw.b.y;
        sample->touch = (u8)raw.b.touch;
        sample->validity = (u8)raw.b.valid;
        if (gTpWork.callback) {
            gTpWork.callback(op, 0, (u8)gTpWork.index);
        }
        return;
    }
    if (!(value & 0x1000000)) {
        return;
    }
    switch (command & 0xff) {
    case 0:
        switch (op) {
        case 0: {
            Raw raw;

            raw.h[0] = *(u16 *)0x027fffaa;
            raw.h[1] = *(u16 *)0x027fffac;
            gTpWork.status = 0;
            gTpWork.sample.x = raw.b.x;
            gTpWork.sample.y = raw.b.y;
            gTpWork.sample.touch = (u8)raw.b.touch;
            gTpWork.sample.validity = (u8)raw.b.valid;
            break;
        }
        case 1:
            gTpWork.status = 2;
            break;
        case 2:
            gTpWork.status = 0;
            break;
        }
        gTpWork.pendingRequests &= ~(1 << op);
        if (gTpWork.callback) {
            gTpWork.callback(op, 0, 0);
        }
        return;
    case 4:
        result = 3;
        goto reportError;
    case 2:
        result = 1;
        goto reportError;
    case 3:
        result = 2;
    reportError: {
            void (*callback)(int, int, int);
            u16 pendingRequests;

            gTpWork.errors |= 1 << op;
            /* The cast keeps the original load and store order for gTpWork.pendingRequests. */
            u16 *masks = (u16 *)&gTpWork;

            pendingRequests = masks[27];
            pendingRequests &= ~(1 << op);
            callback = gTpWork.callback;
            masks[27] = pendingRequests;
            if (callback) {
                callback(op, (u8)result, 0);
            }
        }
        break;
    default:
        OS_HaltForever();
        break;
    }
}
