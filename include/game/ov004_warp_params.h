#ifndef OV004_WARP_PARAMS_H
#define OV004_WARP_PARAMS_H

/* What the WARPSTAR client and the settings program hand each other. */

/* How the WARPSTAR set-up is doing, for the program that started it. */
typedef struct {
    int step;           /* 1 to 5: running, 6: done, 7: ended */
    int timeLeft;       /* milliseconds, -1 for no limit */
    int result;         /* 1, or the error below 0 */
} WarpStatus;

/* The settings handed out. */
typedef struct {
    char name[0x20];
    int security;       /* 0 none, 1 to 3 WEP, 4 and 5 WPA */
    int keyIndex;
    u8 wepKeys[4][0x20];
    char wpaKey[0x40];
} WarpSettings;

#endif
