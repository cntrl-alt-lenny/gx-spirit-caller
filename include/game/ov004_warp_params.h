#ifndef OV004_WARP_PARAMS_H
#define OV004_WARP_PARAMS_H

/* What the WARPSTAR client and the settings program hand each other. */

/* WarpStatus.step. From WARP_STEP_STARTED to WARP_STEP_HAS_KEY the set-up is running. */
enum {
    WARP_STEP_STARTED = 1,
    WARP_STEP_SCANNED,          /* and nothing found yet */
    WARP_STEP_FOUND,
    WARP_STEP_ANSWERED,         /* the access point's first message has come */
    WARP_STEP_HAS_KEY,          /* and its half of the key */
    WARP_STEP_DONE,
    WARP_STEP_ENDED             /* without success */
};

/* WarpStatus.result */
enum {
    WARP_WRONG_MOMENT = -10,    /* running already, or nothing to stop */
    WARP_NO_THREAD = -9,
    WARP_STOPPED = -8,
    WARP_TOO_MANY = -6,         /* more networks than the scan has room for */
    WARP_NO_KEY = -4,           /* no time left for the access point's half of the key */
    WARP_NOT_FOUND = -3,        /* no time left before its first message */
    WARP_NO_NETWORK = -2,       /* the driver or a socket failed, or the settings did not come */
    WARP_NO_MEMORY = -1,
    WARP_OK = 1
};

/* How the WARPSTAR set-up is doing, for the program that started it. */
typedef struct {
    int step;           /* WARP_STEP_... */
    int timeLeft;       /* milliseconds, -1 for no limit */
    int result;         /* WARP_OK, or the error below 0 */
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
