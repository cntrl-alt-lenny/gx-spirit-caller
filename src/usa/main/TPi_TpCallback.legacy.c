#include "../game/touch_driver.h"

typedef unsigned short u16;
typedef unsigned char u8;

typedef union {
    struct {
        unsigned x : 12;
        unsigned y : 12;
        unsigned touch : 1;
        unsigned validity : 2;
        unsigned pad : 5;
    } fields;
    u16 halves[2];
} PackedTouchSample;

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
        PackedTouchSample raw;
        TouchSample *sample;

        gTpWork.index++;
        if (gTpWork.index >= gTpWork.count) {
            gTpWork.index = 0;
        }
        sample = &gTpWork.samples[gTpWork.index];
        raw.halves[0] = *(u16 *)0x027fffaa;
        raw.halves[1] = *(u16 *)0x027fffac;
        sample->x = raw.fields.x;
        sample->y = raw.fields.y;
        sample->touch = (u8)raw.fields.touch;
        sample->validity = (u8)raw.fields.validity;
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
            PackedTouchSample raw;

            raw.halves[0] = *(u16 *)0x027fffaa;
            raw.halves[1] = *(u16 *)0x027fffac;
            gTpWork.samplingStatus = 0;
            gTpWork.sample.x = raw.fields.x;
            gTpWork.sample.y = raw.fields.y;
            gTpWork.sample.touch = (u8)raw.fields.touch;
            gTpWork.sample.validity = (u8)raw.fields.validity;
            break;
        }
        case 1:
            gTpWork.samplingStatus = 2;
            break;
        case 2:
            gTpWork.samplingStatus = 0;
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

            pendingRequests = gTpWork.pendingRequests;
            pendingRequests &= ~(1 << op);
            callback = gTpWork.callback;
            gTpWork.pendingRequests = pendingRequests;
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
