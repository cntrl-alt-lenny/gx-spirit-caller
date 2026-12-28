/* The touch panel driver (TP_...): one reading, and the part of its work memory that our files
 * read. */
#ifndef GAME_TOUCH_PANEL_H_
#define GAME_TOUCH_PANEL_H_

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

typedef struct {
    unsigned char unk00[0x30];  /* the calibration is at 0x18 */
    unsigned short calibrated;  /* 0x30 */
    unsigned short unk32;
    unsigned short errors;      /* 0x34: a bit for each kind of request that failed */
} TpWork;

#endif
