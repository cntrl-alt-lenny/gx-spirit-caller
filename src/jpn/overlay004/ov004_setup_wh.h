#ifndef OV004_SETUP_WH_H
#define OV004_SETUP_WH_H

/* The settings program's copy of the "WH" wireless helper from the Nitro SDK
 * samples. Its messages still name it "DWCi_MOV_WH". */

#include "game/types.h"

typedef struct {
    u32 *userGameInfo;
    u16 userGameInfoLength;
    u16 reserved06;
    u32 ggid;
    u16 tgid;
    u16 entryFlag;
    u16 maxEntry;
    u16 multiBootFlag;
    u16 keySharingFlag;
    u16 continuousFlag;
    u16 beaconPeriod;
    u8 reserved1a[0x18];
    u16 channel;
    u16 parentMaxSize;
    u16 childMaxSize;
    u8 reserved38[8];
} WMParentParam;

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

/* What each console sent, for one round: who takes part, who has answered, and
 * the pieces in the order of the consoles' numbers. */
typedef struct {
    u16 aidBitmap;
    u16 receivedBitmap;
    u16 data[254];
} WMDataSet;

/* The library's work area for sharing data. Key sharing uses the same. */
typedef struct {
    WMDataSet ds[4];
    u16 seqNum[4];
    u16 writeIndex;
    u16 sendIndex;
    u16 readIndex;
    u16 aidBitmap;
    u16 dataLength;
    u16 stationNumber;
    u16 dataSetLength;
    u16 port;
    u16 doubleMode;
    u16 currentSeqNum;
    u16 state;
    u16 reserved[1];
} WMDataSharingInfo;

typedef struct WhWork {
    WMParentParam parentParam;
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
    u8 reserved62[0x1e];
    u8 wmBuffer[0xf00];
    u8 sendBuffer[0xe0];
    u8 recvBuffer[0x240];
    int sendBufferSize;
    int recvBufferSize;
    u8 reserved12a8[0x100];
    int reserved13a8;
    int (*callback)(void *arg, struct WhWork *work);
    int reserved13b0;
    u8 reserved13b4[0xc];
    u8 key[0x20];
    WMDataSharingInfo dataSharing;
    WMDataSet dataSet;
    WMDataSharingInfo keySharing;
} WhWork;

typedef void (*WhTraceFunc)(u32 mask, const char *format, ...);

extern WhWork *data_ov004_02293a08;
extern WhTraceFunc data_ov004_02293a04;

#define WH_TRACE_MASK 0x8000000

extern const char data_ov004_0220b170[];    /* "unknown indicate, state = %d\n" */

/* Records an error. */
extern void func_ov004_021fc9b0(int error);
/* Enters a state. */
extern void func_ov004_021fc9d0(int state);

#endif
