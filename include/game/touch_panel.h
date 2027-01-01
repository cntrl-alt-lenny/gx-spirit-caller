/* One touch reading and the touch panel driver's work memory. */
#ifndef GAME_TOUCH_PANEL_H_
#define GAME_TOUCH_PANEL_H_

#include "game/touch_calibration.h"

typedef struct TouchSample {
    short x, y;              /* as read, or in pixels once calibrated */
    unsigned short touch;    /* nonzero while the stylus is down */
    unsigned short validity; /* 0: both coordinates can be used */
} TouchSample;

/* What turns one coordinate as read into a pixel. */
typedef struct {
    int origin;  /* what reads as pixel 0, in quarters of a unit */
    int dotSize; /* quarters of a unit per 64 pixels */
    int scale;   /* 0x10000000 / dotSize, or 0 */
} TpAxis;

typedef struct {
    TpAxis x, y;
} TpCalibration;

/* Requests to the other processor. In `errors` and `pendingRequests` each has the bit 1 << request. */
enum {
    TP_REQUEST_SAMPLE = 0,
    TP_REQUEST_AUTO_START = 1,
    TP_REQUEST_AUTO_STOP = 2,
    TP_AUTO_SAMPLE = 16         /* no request: one reading while automatic sampling runs */
};

/* Results for the callback. 1 to 3 are errors that the other processor reports. */
enum { TP_RESULT_OK = 0, TP_RESULT_CHANNEL_FAILED = 4 };

typedef struct {
    void (*callback)(int request, int result, int index);
    TouchSample sample;
    unsigned short index, frequency;
    TouchSample *samples;
    unsigned short count, pad16;
    TpCalibration calibration;  /* 0x18 */
    unsigned short calibrated;  /* 0x30 */
    volatile unsigned short samplingStatus;
    volatile unsigned short errors;      /* 0x34: a bit for each kind of request that failed */
    volatile unsigned short pendingRequests;
} TpWork;

extern int TP_CalcCalibrateParam(TouchCalibration *calibration, unsigned short rawX1,
    unsigned short rawY1, unsigned short screenX1, unsigned short screenY1, unsigned short rawX2,
    unsigned short rawY2, unsigned short screenX2, unsigned short screenY2);
extern unsigned int TP_CheckError(unsigned int mask);
extern void TP_GetCalibratedPoint(TouchSample *result, const TouchSample *raw);
extern unsigned int TP_GetLatestIndexInAuto(void);
extern void TP_Init(void);
extern void TP_RequestAutoSamplingStartAsync(unsigned int line, unsigned int frequency,
    void *entries, unsigned int count);
extern void TP_RequestAutoSamplingStopAsync(void);
extern void TP_RequestSamplingAsync(void);
extern void TP_WaitBusy(int mask);
extern int TP_WaitRawResult(TouchSample *out);
extern void TPi_TpCallback(int unused, unsigned int value, int error);

#endif
