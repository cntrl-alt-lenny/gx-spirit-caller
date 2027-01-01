/* game/wireless_library.h: the wireless library (WM_...) below the wireless helper (wireless.h) and
 * download play (download_play.h).
 *
 * The other processor runs the radio. A WM_ function checks the present state, stores the caller's
 * callback under the command's number and sends the command; its answer comes back as a WmEvent in
 * WmReceiveFifo, which calls the callback. The other processor writes WmStatus, so its members
 * are taken out of the data cache before they are read.
 *
 * Offsets are from this game's code. The WM_ERRCODE_ and WM_STATECODE_ names are the ones that the
 * game prints (Wh_GetErrorName.c has a shorter list); all other names are ours. */
#ifndef GAME_WIRELESS_LIBRARY_H_
#define GAME_WIRELESS_LIBRARY_H_

/* What the functions return, and WmEvent's error. */
enum {
    WM_ERRCODE_SUCCESS,
    WM_ERRCODE_FAILED,
    WM_ERRCODE_OPERATING,       /* the command was sent, the callback will tell */
    WM_ERRCODE_ILLEGAL_STATE,
    WM_ERRCODE_WM_DISABLE,
    WM_ERRCODE_NO_DATASET,
    WM_ERRCODE_INVALID_PARAM,
    WM_ERRCODE_NO_CHILD,
    WM_ERRCODE_FIFO_ERROR,
    WM_ERRCODE_TIMEOUT,
    WM_ERRCODE_SEND_QUEUE_FULL,
    /* These come from the wireless helper and in events; no WM_ function returns them. */
    WM_ERRCODE_NO_ENTRY,
    WM_ERRCODE_OVER_MAX_ENTRY,
    WM_ERRCODE_INVALID_POLLBITMAP,
    WM_ERRCODE_SEND_FAILED = 15
};

/* What an event reports. */
enum {
    WM_STATECODE_PARENT_START = 0,
    WM_STATECODE_BEACON_SENT = 2,
    WM_STATECODE_SCAN_START = 3,
    WM_STATECODE_PARENT_NOT_FOUND = 4,
    WM_STATECODE_PARENT_FOUND = 5,
    WM_STATECODE_CONNECT_START = 6,
    WM_STATECODE_CONNECTED = 7,
    WM_STATECODE_BEACON_LOST = 8,
    WM_STATECODE_DISCONNECTED = 9,
    WM_STATECODE_MP_START = 10,
    WM_STATECODE_MPEND_IND = 11,
    WM_STATECODE_MP_IND = 12,
    WM_STATECODE_MPACK_IND = 13,
    WM_STATECODE_DCF_START = 14,
    WM_STATECODE_DCF_IND = 15,
    WM_STATECODE_BEACON_RECV = 16,
    WM_STATECODE_DISASSOCIATE = 17,
    WM_STATECODE_REASSOCIATE = 18,
    WM_STATECODE_AUTHENTICATE = 19,
    WM_STATECODE_PORT_RECV = 21,
    WM_STATECODE_FIFO_ERROR = 22,
    WM_STATECODE_INFORMATION = 23,
    WM_STATECODE_PORT_INIT = 25, /* WM_SetPortCallback's first call */
    WM_STATECODE_DISCONNECTED_FROM_MYSELF = 26
};

/* The commands, each after the function that sends it. */
enum {
    WM_COMMAND_INITIALIZE = 0,
    WM_COMMAND_RESET = 1,
    WM_COMMAND_END = 2,
    WM_COMMAND_ENABLE = 3,
    WM_COMMAND_DISABLE = 4,
    WM_COMMAND_POWER_ON = 5,
    WM_COMMAND_POWER_OFF = 6,
    WM_COMMAND_SET_PARENT_PARAMETER = 7,
    WM_COMMAND_START_PARENT = 8,
    WM_COMMAND_END_PARENT = 9,
    WM_COMMAND_START_SCAN = 10,
    WM_COMMAND_END_SCAN = 11,
    WM_COMMAND_START_CONNECT = 12,
    WM_COMMAND_DISCONNECT = 13,
    WM_COMMAND_START_MP = 14,
    WM_COMMAND_SET_MP_DATA = 15,
    WM_COMMAND_END_MP = 16,
    WM_COMMAND_START_DCF = 17,
    WM_COMMAND_SET_DCF_DATA = 18,
    WM_COMMAND_END_DCF = 19,
    WM_COMMAND_SET_WEP_KEY = 20,
    WM_COMMAND_SET_GAME_INFO = 24,
    WM_COMMAND_SET_BEACON_INDICATION = 25,
    WM_COMMAND_SET_LIFE_TIME = 29,
    WM_COMMAND_MEASURE_CHANNEL = 30,
    WM_COMMAND_START_SCAN_EX = 38,
    WM_COMMAND_SET_WEP_KEY_EX = 39,
    WM_COMMAND_COUNT = 44,
    /* Not commands: events that come without one. */
    WM_EVENT_INDICATION = 0x80, /* to the callback of WM_SetIndCallback */
    WM_EVENT_DATA_SENT = 0x81,  /* passed on as WM_COMMAND_SET_MP_DATA */
    WM_EVENT_PORT = 0x82        /* to the callback of WM_SetPortCallback */
};

/* WmStatus.state. The names are after the functions that ask for the state. */
enum {
    WM_STATE_INITIALIZED = 0,   /* WM_Enable, WM_Finish */
    WM_STATE_ENABLED = 1,       /* WM_PowerOn, WM_Disable */
    WM_STATE_IDLE = 2,          /* WM_StartScan, WMi_StartParentEx, WM_End */
    WM_STATE_3 = 3,             /* a scan can start in it; meaning open */
    WM_STATE_SCAN = 5,          /* WM_EndScan */
    WM_STATE_PARENT = 7,        /* WM_EndParent */
    WM_STATE_CHILD = 8,         /* WM_StartDCF */
    WM_STATE_PARENT_MP = 9,
    WM_STATE_CHILD_MP = 10,
    WM_STATE_CHILD_DCF = 11     /* WM_EndDCF */
};

#define WM_AID_COUNT 16         /* the parent is 0, its children are 1 to 15 */
#define WM_PORT_COUNT 16
#define WM_MP_DATA_MAX 0x200
#define WM_DCF_DATA_MAX 0x5e4
#define WM_EVENT_BUFFER_SIZE 0x100
#define WM_COMMAND_BUFFER_FREE 0x8000 /* in the first halfword of a command buffer */

#include "wm_records.h"

/* Written by the other processor. */
typedef struct {
    unsigned short state;       /* 0x000: WM_STATE_... */
    unsigned char unk002[0xa];
    int mpStarted;              /* 0x00c: packets are being exchanged */
    int dcfStarted;             /* 0x010 */
    unsigned char unk014[0x28];
    unsigned short mpSendSize;  /* 0x03c */
    unsigned short mpReceiveSize; /* 0x03e: from one console */
    unsigned char unk040[0x32];
    unsigned short receivedSize; /* 0x072: how much of a received buffer leaves the cache */
    unsigned char unk074[8];
    void *excludedSendAddress; /* 0x07c */
    unsigned char unk080[6];
    unsigned short mpReadyAids; /* 0x086: WMi_GetMPReadyAIDs */
    unsigned char unk088[0x14];
    unsigned short skipMpSizeCheck; /* 0x09c */
    unsigned char unk09e[0x1e];
    unsigned short linkLevel;   /* 0x0bc */
    unsigned char unk0be[8];
    unsigned short childMpReady; /* 0x0c6 */
    unsigned char unk0c8[0x30];
    unsigned short maxChildren; /* 0x0f8 (guess): packets the parent makes room for */
    unsigned char unk0fa[0x88];
    unsigned short childAids;   /* 0x182: the children connected to this parent */
    unsigned char unk184[4];
    unsigned short isChild;     /* 0x188 (guess): 0 on the parent; may be a child's own aid */
    unsigned char unk18a[0x676];
} WmStatus;                     /* 0x800 bytes; WM_ReadStatus copies WM_STATUS_COPY_SIZE */

#define WM_STATUS_COPY_SIZE 0x7c0

/* gWmSystemWork, at the start of the caller's 0xf00 bytes (WmInitCore). */
typedef struct {
    void *sharedWork; /* 0x000: 0x300 bytes */
    WmStatus *status;           /* 0x004 */
    unsigned int unk008;
    void *unk00c;               /* 0x00c: 0x100 bytes */
    WmEvent *eventBuffer;       /* 0x010: WM_EVENT_BUFFER_SIZE bytes; an event that lies elsewhere
                                 * is in a command buffer, which is free again after it */
    unsigned short dma;         /* 0x014 */
    unsigned short skipStatusInvalidate; /* 0x016 */
    WmCallback callbacks[WM_COMMAND_COUNT]; /* 0x018: by command */
    WmCallback indicationCallback; /* 0x0c8 */
    WmCallback portCallbacks[WM_PORT_COUNT]; /* 0x0cc */
    int portArgs[WM_PORT_COUNT]; /* 0x10c */
    unsigned int connectedAids; /* 0x14c */
    unsigned short aid;         /* 0x150: this console's */
} WmWork;                       /* 0x154 bytes; the next area starts at 0x200 */

/* WmMpOptions.flags: which members count. The rest of WM_StartMPEx's 0x1e03 is not known. */
enum {
    WM_MP_FREQUENCY = 1,        /* (guess) which of the first two bits is which */
    WM_MP_UNK06 = 2,
    WM_MP_UNK08 = 4
};

/* How packets are exchanged: WMi_StartMP. */
typedef struct {
    unsigned int flags;         /* 0x00 */
    unsigned short frequency;   /* 0x04 */
    unsigned short unk06;       /* 0x06: always the same number as frequency */
    unsigned short unk08;       /* 0x08: the same, or not used */
    unsigned char pad0a[12];
    unsigned short unk16;
    unsigned char unk18;
    unsigned char unk19;
    unsigned char unk1a;
    unsigned char unk1b;
} WmMpOptions;                  /* 0x1c bytes */

/* What the children sent to the parent in one exchange. */
typedef struct {
    unsigned short length;      /* 0x0 (guess): 0 and 0xffff: nothing to read */
    unsigned short unk02;
    unsigned short aid;         /* 0x4 */
    unsigned short unk06[2];
    unsigned char data[1];      /* 0xa */
} WmReceivedEntry;

typedef struct {
    unsigned short unk00[2];
    unsigned short count;       /* 0x4 */
    unsigned short entrySize;   /* 0x6: from one entry to the next */
    unsigned short unk08;
    unsigned char entries[1];   /* 0xa: WmReceivedEntry */
} WmReceivedData;

#include "game/wm_sharing.h"

extern WmWork *gWmSystemWork;
extern unsigned short gWmInitialized;    /* 1 between WM_Init and WM_Finish */

/* Inner functions. WMi_SendCommand: `count` words follow. Both return WM_ERRCODE_OPERATING or
 * WM_ERRCODE_FIFO_ERROR; the callers also handle a 0. */
void WMi_SetCallbackTable(int index, int callback);
int WMi_SendCommand(int command, unsigned short count, ...);
int WMi_SendCommandDirect(const void *command, int size);
int WMi_StartMP(WmCallback callback, void *receiveBuffer, int receiveSize, void *sendBuffer,
    unsigned short sendSize, const WmMpOptions *options);
int WMi_GetMPReadyAIDs(void);
void WmClearFifoRecvFlag(void);

int WM_Init(int work, int dma);
int WM_Initialize(void *work, WmCallback callback, int dma);
int WM_Reset(WmCallback callback);
int WM_End(WmCallback callback);
int WM_SetIndCallback(WmCallback callback);
int WM_SetPortCallback(int port, WmCallback callback, int arg);
int WM_SetLifeTime(int callback, int b, int c, int d, unsigned short e);
int WM_SetParentParameter(WmCallback callback, WmParentParameter *parameter);
int WMi_StartParentEx(void *callback, int option);
int WM_SetBeaconIndication(int callback, int enabled);
int WM_SetGameInfo(WmCallback callback, void *info, unsigned int size, int gameGroup,
    unsigned short groupId, unsigned char flags);
int WM_StartScan(WmCallback callback, WmScanParameter *parameter);
struct WcmScanParam;            /* game/library_objects.h */
int WM_StartScanEx(WmCallback callback, struct WcmScanParam *param);
int WM_StartConnectEx(WmCallback callback, unsigned short *parent, void *unk08, unsigned int unk20,
    unsigned short unk26);
int WM_Disconnect(WmCallback callback, unsigned int aid);
int WM_SetDCFData(WmCallback callback, const void *mac, void *data, unsigned int size);
unsigned short WM_GetNextTgid(void);

/* The sizes that the buffers of WM_StartMP need, 0 in a wrong state. */
int WM_GetMPReceiveBufferSize(void);
int WM_GetMPSendBufferSize(void);
int WM_StartMP(WmCallback callback, void *receiveBuffer, int receiveSize, void *sendBuffer,
    unsigned short sendSize, unsigned short frequency);
int WM_StartMPEx(WmCallback callback, void *receiveBuffer, int receiveSize, void *sendBuffer,
    unsigned short sendSize, unsigned short frequency, unsigned short g, int h, int i, int j,
    int k);
int WM_EndMP(WmCallback callback);
int WM_SetMPDataToPortEx(WmCallback callback, void *arg, void *data, unsigned int size,
    unsigned short aids, unsigned short port, unsigned short priority);

void WmDataSharingSetDataCallback(WmEvent *event);
void WmDataSharingReceiveData(WmDataSharing *sharing, int aid, void *src);
void WmDataSharingSendDataSet(WmDataSharing *sharing, int leaveOut);

#endif /* GAME_WIRELESS_LIBRARY_H_ */
