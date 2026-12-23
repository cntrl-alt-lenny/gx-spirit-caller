#ifndef OV004_SETUP_WH_H
#define OV004_SETUP_WH_H

/* The settings program's copy of the "WH" wireless helper from the Nitro SDK
 * samples. Its messages still name it "DWCi_MOV_WH". */

#include "game/types.h"

enum {
    WH_STATE_BUSY = 3,          /* the driver works on a request */
    WH_STATE_CONNECTED = 4,
    WH_STATE_DATA_SHARING = 5,
    WH_STATE_KEY_SHARING = 6,
    WH_STATE_ERROR = 9
};

enum {
    WH_MODE_KEY_SHARE_PARENT = 2,
    WH_MODE_DATA_SHARE_PARENT = 4
};

enum {
    WM_STATE_PARENT_START = 0,
    WM_STATE_BEACON_SENT = 2,
    WM_STATE_CONNECTED = 7,
    WM_STATE_DISCONNECTED = 9,
    WM_STATE_MP_START = 10,
    WM_STATE_MPEND_IND = 11,
    WM_STATE_MP_IND = 12,
    WM_STATE_MPACK_IND = 13
};

#define WM_RESULT_SUCCESS 0
#define WM_RESULT_OPERATING 2

/* What the driver hands to the callback of starting a parent. */
typedef struct {
    u16 apiId;
    u16 errorCode;
    u16 commandId;
    u16 commandResult;
    u16 state;
    u8 macAddress[6];
    u16 aid;
} WMStartParentCallback;

/* The same for starting the exchange of packets. */
typedef struct {
    u16 apiId;
    u16 errorCode;
    u16 state;
} WMStartMPCallback;

typedef struct {
    u32 data[0x208];
} WMDataSharingInfo;

typedef struct {
    u8 parentParam[0x40];
    int state;
    int mode;
    u32 reserved48;
    int (*acceptChild)(WMStartParentCallback *callback);
    u16 reserved50;
    u16 connectedAids;
    int error;
    u32 random;
    u16 channel;
    u16 busyRatio;              /* lowest measured, in per cent */
    u16 quietChannels;          /* the channels with that ratio */
    u8 buffers[0x137e];
    WMDataSharingInfo dataSharing;
} WhWork;

typedef void (*WhTraceFunc)(u32 mask, const char *format, ...);

extern WhWork *data_ov004_02293c68;
extern WhTraceFunc data_ov004_02293c64;

#define WH_TRACE_MASK 0x8000000

extern const char data_ov004_0220b3d0[];    /* "unknown indicate, state = %d\n" */

/* Records an error. */
extern void func_ov004_021fcc10(int error);
/* Enters a state. */
extern void func_ov004_021fcc30(int state);

#endif
