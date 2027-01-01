#include "game/touch_driver.h"
#include "game/shared_work.h"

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

/* Takes the answers of the other processor about the touch screen: stores a reading, notes whether
 * automatic sampling runs, or keeps the error, and tells the callback. */
void TPi_TpCallback(int unused, unsigned int value, int error) {
    u16 command = (u16)value;
    u16 op = (command & 0x7f00) >> 8;
    u16 result;

    if (error) {
        gTpWork.errors |= 1 << op;
        if (gTpWork.callback) {
            gTpWork.callback(op, TP_RESULT_CHANNEL_FAILED, 0);
        }
        return;
    }
    if (op == TP_AUTO_SAMPLE) {
        PackedTouchSample raw;
        TouchSample *sample;

        gTpWork.index++;
        if (gTpWork.index >= gTpWork.count) {
            gTpWork.index = 0;
        }
        sample = &gTpWork.samples[gTpWork.index];
        raw.halves[0] = SHARED_TOUCH[0];
        raw.halves[1] = SHARED_TOUCH[1];
        sample->x = raw.fields.x;
        sample->y = raw.fields.y;
        sample->touch = (u8)raw.fields.touch;
        sample->validity = (u8)raw.fields.validity;
        if (gTpWork.callback) {
            gTpWork.callback(op, TP_RESULT_OK, (u8)gTpWork.index);
        }
        return;
    }
    if (!(value & 0x1000000)) {
        return;
    }
    switch (command & 0xff) {
    case 0:
        switch (op) {
        case TP_REQUEST_SAMPLE: {
            PackedTouchSample raw;

            raw.halves[0] = SHARED_TOUCH[0];
            raw.halves[1] = SHARED_TOUCH[1];
            gTpWork.samplingStatus = 0;
            gTpWork.sample.x = raw.fields.x;
            gTpWork.sample.y = raw.fields.y;
            gTpWork.sample.touch = (u8)raw.fields.touch;
            gTpWork.sample.validity = (u8)raw.fields.validity;
            break;
        }
        case TP_REQUEST_AUTO_START:
            gTpWork.samplingStatus = 2;
            break;
        case TP_REQUEST_AUTO_STOP:
            gTpWork.samplingStatus = 0;
            break;
        }
        gTpWork.pendingRequests &= ~(1 << op);
        if (gTpWork.callback) {
            gTpWork.callback(op, TP_RESULT_OK, 0);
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
