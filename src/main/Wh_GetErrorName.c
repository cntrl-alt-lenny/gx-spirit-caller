/* The wireless helper ("WH", after the names in its own messages): scanning,
 * connecting as parent or child, and sharing data or keys.
 *
 * One original file. Its variables are reached through the first of them,
 * gWhConnectToFirst, which only happens when the file defines them, and the
 * buffers are 32-byte aligned, as the wireless library asks. That alignment
 * also decides how the assertions compile. */
/* The WH_ and WM_ names of states, results and events are the ones that the game prints. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int BOOL;

#define FALSE 0
#define TRUE 1
#define ALIGNED(n) __attribute__((aligned(n)))

/* The states, in the order of the table of their names. */
enum {
    WH_SYSSTATE_STOP,
    WH_SYSSTATE_IDLE,
    WH_SYSSTATE_SCANNING,
    WH_SYSSTATE_BUSY,
    WH_SYSSTATE_CONNECTED,
    WH_SYSSTATE_DATASHARING,
    WH_SYSSTATE_KEYSHARING,
    WH_SYSSTATE_MEASURECHANNEL,
    WH_SYSSTATE_CONNECT_FAIL,
    WH_SYSSTATE_ERROR,
    WH_SYSSTATE_FATAL
};

/* Parent and child take turns: multi-packet, key sharing, data sharing. */
enum {
    ROLE_PACKET_PARENT,
    ROLE_PACKET_CHILD,
    ROLE_KEY_PARENT,
    ROLE_KEY_CHILD,
    ROLE_DATA_PARENT,
    ROLE_DATA_CHILD
};

/* The result codes, in the order of the table of their names. */
enum {
    WM_ERRCODE_SUCCESS,
    WM_ERRCODE_FAILED,
    WM_ERRCODE_OPERATING,
    WM_ERRCODE_ILLEGAL_STATE,
    WM_ERRCODE_NO_ENTRY = 11,
    WM_ERRCODE_OVER_MAX_ENTRY,
    WM_ERRCODE_SEND_FAILED = 15,
    WH_ERRCODE_DISCONNECTED = 20,
    WH_ERRCODE_PARENT_NOT_FOUND,
    WH_ERRCODE_NO_RADIO,
    ERROR_COUNT
};

/* What a callback reports, in the order of the table of the names. */
enum {
    WM_STATECODE_PARENT_START = 0,
    WM_STATECODE_BEACON_SENT = 2,
    WM_STATECODE_SCAN_START,
    WM_STATECODE_PARENT_NOT_FOUND,
    WM_STATECODE_PARENT_FOUND,
    WM_STATECODE_CONNECT_START,
    WM_STATECODE_CONNECTED,
    WM_STATECODE_BEACON_LOST,
    WM_STATECODE_DISCONNECTED,
    WM_STATECODE_MP_START,
    WM_STATECODE_MPEND_IND,
    WM_STATECODE_MP_IND,
    WM_STATECODE_MPACK_IND,
    WM_STATECODE_PORT_RECV = 21,
    WM_STATECODE_DISCONNECTED_FROM_MYSELF = 26,
    EVENT_COUNT
};

#define NO_CHANNEL_LEFT 24 /* no channel left to measure */
#define PACKET_PORT 14
#define SHARING_PORT 13
#define OTHER_GAME_GROUP 0x53 /* the other group a child may join */
#define CHANNELS_RADIO_OFF 0x8000

typedef struct { u16 unk0, error; } Callback;
typedef struct { u16 unk0, error, state; } MPCallback;
typedef struct {
    u16 unk0, error;
    u8 pad4[4];
    u16 state;
    u8 pada[6];
    u16 aid;
} ParentCallback;
typedef struct {
    u16 unk0, error;
    u8 pad4[4];
    u16 state;
    u16 aid;
} ChildCallback;
typedef struct {
    u16 unk0, error;
    u8 pad4[4];
    u16 state;
    u8 mac[6];
    u8 pad10[0x26];
    u16 infoSize, infoMark;
    u8 pad3a[2];
    u32 gameGroup;
    u8 pad40[3];
    u8 infoFlags;
} ScanCallback;
typedef struct {
    u16 unk0, error;
    u8 pad4[4];
    u16 channel, load;
} MeasureCallback;
typedef struct {
    u16 unk0, error, state, unk6, unk8, unka;
    void *data;
    u16 length, aid;
} PortCallback;
typedef struct {
    u16 unk0, error;
    u8 pad4[0x1c];
    void (*done)(BOOL ok);
} SendCallback;

typedef struct {
    void *foundParent;
    u16 channel, timePerChannel;
    u16 wantedMac[3];
    u16 unke[9];
} ScanParam;

typedef struct {
    void *beaconInfo;
    u16 beaconInfoSize, pad6;
    u32 gameGroup;
    u16 sessionId, openToChildren, maxChildren, unk12, sharesKeys, unk16, beaconInterval;
    u16 unk1a[12];
    u16 channel, parentPacketSize, childPacketSize;
    u16 unk38[4];
} ParentParam;

/* What the library writes about a parent that it found. It fills in 0xc0 bytes;
 * the next variable starts after 0x2c0. */
typedef struct { u16 unk0[0x160]; } ParentInfo;

/* Key sharing is data sharing with a fixed size, so both use this. */
typedef struct {
    u16 data[4][0x100];
    u16 values[4];
    u16 index, completed, unk80c, mask, stride, count, size, port, mode, unk81a, status, unk81e;
} SharingInfo;

typedef void (*TraceFunc)(const char *format, ...);
typedef void (*ReceiveFunc)(u16 aid, void *data, u16 length);
typedef u16 (*KeyFunc)(void *key, void *parent);

extern char *data_020c6390[];
extern char *data_020c63bc[];
extern char *data_020c6418[];
extern char data_020c6484[], data_020c6488[], data_020c6490[], data_020c6494[], data_020c64c4[],
    data_020c64f4[], data_020c6530[], data_020c6550[], data_020c6578[], data_020c6598[], data_020c65b4[],
    data_020c65cc[], data_020c65e4[], data_020c661c[], data_020c6634[], data_020c664c[], data_020c6660[],
    data_020c6670[], data_020c6698[], data_020c66c8[], data_020c66f4[], data_020c6708[], data_020c6728[],
    data_020c6744[], data_020c675c[], data_020c6784[], data_020c67b8[], data_020c67dc[], data_020c67f8[],
    data_020c6810[], data_020c682c[], data_020c6840[], data_020c685c[];

extern int OS_DisableIrq(void);
extern int OS_RestoreIrq(int state);
extern void DC_InvalidateRange(void *start, u32 size);
extern void DC_FlushRange(void *start, u32 size);
extern void DC_WaitWriteBufferEmpty(void);
extern void func_02093a20(u8 *mac);
extern void func_02093bfc(void);
extern void MIi_CpuCopy16(const void *src, void *dst, u32 size);
extern void func_02094688(const void *src, void *dst, u32 size);
extern u16 WM_GetDispersionScanPeriod(void);
extern u16 WM_GetDispersionBeaconPeriod(void);
extern int WM_GetAllowedChannel(void);
extern int WM_SetPortCallback(int port, void (*callback)(PortCallback *), void *arg);
extern int WM_SetIndCallback(void (*callback)(Callback *));
extern int WM_Disconnect(void (*callback)(Callback *), int aid);
extern int WM_StartConnectEx(void (*callback)(ChildCallback *), void *parent, void *ssid, BOOL powerSave, u16 authentication);
extern int WM_EndScan(void (*callback)(Callback *));
extern int WM_StartScan(void (*callback)(ScanCallback *), ScanParam *param);
extern int WM_EndParent(void (*callback)(Callback *));
extern int WM_StartParent(void (*callback)(ParentCallback *));
extern int WM_SetParentParameter(void (*callback)(Callback *), ParentParam *param);
extern int WM_End(void (*callback)(Callback *));
extern int WM_Reset(void (*callback)(Callback *));
extern int WM_Initialize(void *buffer, void (*callback)(Callback *), int dma);
extern int WM_EndMP(void (*callback)(Callback *));
extern int WM_SetMPDataToPortEx(void (*callback)(SendCallback *), void *arg, const void *data, int size, int aids, int port, int priority);
extern int WM_StartMP(void (*callback)(MPCallback *), void *recvBuffer, u16 recvSize, void *sendBuffer, u16 sendSize, u16 frequency);
extern int WM_StartDataSharing(SharingInfo *info, u32 port, u32 aids, int size, BOOL doubled);
extern int WM_EndKeySharing(SharingInfo *info);
extern int WM_StartKeySharing(SharingInfo *info, u32 port);
extern int WM_MeasureChannel(void (*callback)(MeasureCallback *), int how, int threshold, int channel, int time);
extern int WM_SetGameInfo(void (*callback)(Callback *), void *info, int length, u32 gameGroup, u16 sessionId, u8 infoFlags);
extern int WM_SetWEPKey(void (*callback)(Callback *), int mode, void *key);
extern int func_020a6924(void *parent);

static u16 sBestChannel = 0;
static u16 sLowestLoad = 0;
u16 gWhConnectToFirst = 0;             /* connect to the first parent found */
static u16 sPresentAids = 0;
static u16 sWantedChannel = 0;
static u16 sQuietChannels = 0;
static u16 sOwnAid = 0;
static KeyFunc sMakeParentKey = 0;
static int sSendBytes = 0;
static int sRole = 0;
static BOOL (*sAcceptChild)(ParentCallback *) = 0;
static TraceFunc sLog = 0;
static int sFirstError = 0;
static int sState = WH_SYSSTATE_STOP;
static u32 sRandom = 0;
static void (*sOnParentFound)(void *parent) = 0;
static int sReceiveBytes = 0;
static BOOL sReportPictochat = 0;
static KeyFunc sMakeChildKey = 0;
static ReceiveFunc sOnReceive = 0;

u16 data_02191fa0[10] ALIGNED(32) = { 0 };              /* the key of a connection */
ScanParam data_02191fc0 ALIGNED(32) = { 0 };
ParentParam data_02191fe0 ALIGNED(32) = { 0 };
ParentInfo data_02192020 ALIGNED(32) = { 0 };                /* the parent found */
SharingInfo data_021922e0 ALIGNED(32) = { 0 };               /* key sharing */
SharingInfo data_02192b00 ALIGNED(32) = { 0 };               /* data sharing */
u8 data_02193320[0x20] ALIGNED(32) = { 0 };             /* to send */
u8 data_02193340[0x40] ALIGNED(32) = { 0 };             /* the user's game information */
u8 data_02193380[0xc0] ALIGNED(32) = { 0 };             /* received */
u8 data_02193440[0xf00] ALIGNED(32) = { 0 };            /* the library's work area */

static inline BOOL hasGameInfo(ScanCallback *arg) {
    BOOL valid = FALSE;
    if (arg->infoSize >= 16) valid = arg->infoMark == 1;
    return valid;
}

#define STOP_UNLESS(exp) ((void)((exp) || (func_02093bfc(), 0)))
#define LOG(args) if (sLog) sLog args

void Wh_OnParentParametersSet(Callback *arg);
void Wh_OnParentKeySet(Callback *arg);
BOOL Wh_SetParentKey(void);
BOOL Wh_StartParent(void);
void Wh_OnParentEvent(ParentCallback *arg);
BOOL Wh_StartParentPackets(void);
void Wh_OnParentPackets(MPCallback *arg);
BOOL WH_StateInStartParentKeyShare(void);
BOOL WH_StateInEndParentMP(void);
void Wh_OnParentPacketsEnded(Callback *arg);
BOOL WH_StateInEndParent(void);
void Wh_OnParentEnded(Callback *arg);
BOOL Wh_ScanNextChannel(void);
void WH_StateOutStartScan(ScanCallback *arg);
BOOL Wh_EndScan(void);
void WH_StateOutEndScan(Callback *arg);
BOOL Wh_SetChildKey(void);
void WH_StateOutSetChildWEPKey(Callback *arg);
BOOL WH_StateInStartChild(void);
void Wh_OnChildEvent(ChildCallback *arg);
BOOL WH_StateInStartChildMP(void);
void WH_StateOutStartChildMP(MPCallback *arg);
BOOL WH_StateInStartChildKeyShare(void);
BOOL Wh_EndChildPackets(void);
void Wh_OnChildPacketsEnded(Callback *arg);
BOOL Wh_LeaveParent(void);
void Wh_OnParentLeft(Callback *arg);
BOOL Wh_StartReset(void);
void Wh_OnReset(Callback *arg);
void Wh_OnDataSent(SendCallback *arg);
void Wh_OnPortEvent(PortCallback *arg);
void Wh_OnEnded(Callback *arg);
int Wh_MeasureNextChannel(int channel);
void Wh_OnChannelMeasured(MeasureCallback *arg);
int Wh_StartMeasuring(void (*callback)(MeasureCallback *), int channel);
short Wh_PickRandomChannel(u16 bitmap);
void Wh_OnIndication(Callback *arg);
BOOL Wh_StartManager(void);
void Wh_OnManagerStarted(Callback *arg);
void Wh_Reset(void);
void WH_Finalize(void);
void Wh_OnGameInfoSet(Callback *arg);

char *Wh_GetErrorName(int code) {
    if (code >= 0 && (u32)code < ERROR_COUNT) return data_020c63bc[code];
    return data_020c6484;
}

char *Wh_GetEventName(u32 state) {
    if (state < EVENT_COUNT) return data_020c6418[state];
    return data_020c6484;
}

/* Changes the state. */
void Wh_SetState(int state) {
    LOG((data_020c6488, data_020c6390[sState]));
    sState = state;
    LOG((data_020c6490, data_020c6390[state]));
}

/* Keeps the first error. */
void Wh_SetError(int code) {
    if (sState == WH_SYSSTATE_ERROR || sState == WH_SYSSTATE_FATAL) return;
    sFirstError = code;
}

/* Sets the parameters of the parent. */
BOOL Wh_SetParentParameters(void) {
    int result;
    Wh_SetState(WH_SYSSTATE_BUSY);
    result = WM_SetParentParameter(Wh_OnParentParametersSet, &data_02191fe0);
    if (result == WM_ERRCODE_OPERATING) return TRUE;
    Wh_SetError(result);
    Wh_SetState(WH_SYSSTATE_ERROR);
    return FALSE;
}

void Wh_OnParentParametersSet(Callback *arg) {
    if (arg->error != WM_ERRCODE_SUCCESS) {
        Wh_SetError(arg->error);
        Wh_SetState(WH_SYSSTATE_ERROR);
        return;
    }
    if (sMakeParentKey != 0) {
        if (!Wh_SetParentKey()) Wh_SetState(WH_SYSSTATE_ERROR);
    } else {
        if (!Wh_StartParent()) Wh_SetState(WH_SYSSTATE_ERROR);
    }
}

/* Sets the key of the parent. */
BOOL Wh_SetParentKey(void) {
    int result;
    u16 mode;
    Wh_SetState(WH_SYSSTATE_BUSY);
    mode = sMakeParentKey(data_02191fa0, &data_02191fe0);
    result = WM_SetWEPKey(Wh_OnParentKeySet, mode, data_02191fa0);
    if (result == WM_ERRCODE_OPERATING) return TRUE;
    Wh_SetError(result);
    Wh_SetState(WH_SYSSTATE_ERROR);
    return FALSE;
}

void Wh_OnParentKeySet(Callback *arg) {
    if (arg->error != WM_ERRCODE_SUCCESS) {
        Wh_SetError(arg->error);
        Wh_SetState(WH_SYSSTATE_ERROR);
        return;
    }
    if (!Wh_StartParent()) Wh_SetState(WH_SYSSTATE_ERROR);
}

/* Starts the parent. */
BOOL Wh_StartParent(void) {
    int result;
    if (sState == WH_SYSSTATE_CONNECTED || sState == WH_SYSSTATE_KEYSHARING || sState == WH_SYSSTATE_DATASHARING)
        return TRUE;
    result = WM_StartParent(Wh_OnParentEvent);
    if (result != WM_ERRCODE_OPERATING) {
        Wh_SetError(result);
        return FALSE;
    }
    sOwnAid = 0;
    sPresentAids = 1;
    return TRUE;
}

void Wh_OnParentEvent(ParentCallback *arg) {
    u16 bit = 1 << arg->aid;
    int result;
    if (arg->error != WM_ERRCODE_SUCCESS) {
        Wh_SetError(arg->error);
        Wh_SetState(WH_SYSSTATE_ERROR);
        return;
    }
    switch (arg->state) {
    case WM_STATECODE_CONNECTED:
        LOG((data_020c6494, arg->aid));
        if (sAcceptChild != 0 && !sAcceptChild(arg)) {
            result = WM_Disconnect(0, arg->aid);
            if (result == WM_ERRCODE_OPERATING) return;
            Wh_SetError(result);
            Wh_SetState(WH_SYSSTATE_ERROR);
            return;
        }
        sPresentAids |= bit;
        return;
    case WM_STATECODE_DISCONNECTED:
        LOG((data_020c64c4, arg->aid));
        sPresentAids &= ~bit;
        return;
    case WM_STATECODE_DISCONNECTED_FROM_MYSELF:
        LOG((data_020c64f4, arg->aid));
        return;
    case WM_STATECODE_PARENT_START:
        if (!Wh_StartParentPackets()) Wh_SetState(WH_SYSSTATE_ERROR);
        return;
    case WM_STATECODE_BEACON_SENT:
        return;
    default:
        LOG((data_020c6530, arg->state));
        return;
    }
}

/* Starts the parent's exchange of packets. */
BOOL Wh_StartParentPackets(void) {
    int result;
    if (sState == WH_SYSSTATE_CONNECTED || sState == WH_SYSSTATE_KEYSHARING || sState == WH_SYSSTATE_DATASHARING)
        return TRUE;
    Wh_SetState(WH_SYSSTATE_CONNECTED);
    result = WM_StartMP(Wh_OnParentPackets, data_02193380, sReceiveBytes, data_02193320, sSendBytes, 1);
    if (result == WM_ERRCODE_OPERATING) return TRUE;
    Wh_SetError(result);
    return FALSE;
}

void Wh_OnParentPackets(MPCallback *arg) {
    int result;
    if (arg->error != WM_ERRCODE_SUCCESS) {
        Wh_SetError(arg->error);
        Wh_SetState(WH_SYSSTATE_ERROR);
        return;
    }
    switch (arg->state) {
    case WM_STATECODE_MP_START:
        if (sRole == ROLE_KEY_PARENT) {
            if (sState == WH_SYSSTATE_CONNECTED) {
                if (WH_StateInStartParentKeyShare()) return;
                LOG((data_020c6550));
                Wh_SetState(WH_SYSSTATE_ERROR);
                return;
            } else if (sState == WH_SYSSTATE_KEYSHARING) {
                return;
            } else {
                /* not connected yet: that comes first (without this empty branch the code differs) */
            }
        } else if (sRole == ROLE_DATA_PARENT) {
            u16 aids = 3;      /* the parent and one child */
            result = WM_StartDataSharing(&data_02192b00, SHARING_PORT, aids, 16, TRUE);
            if (result != WM_ERRCODE_SUCCESS) {
                Wh_SetError(result);
                Wh_SetState(WH_SYSSTATE_ERROR);
                return;
            }
            Wh_SetState(WH_SYSSTATE_DATASHARING);
            return;
        }
        Wh_SetState(WH_SYSSTATE_CONNECTED);
        return;
    case WM_STATECODE_MP_IND:
    case WM_STATECODE_MPACK_IND:
    default:
        LOG((data_020c6530, arg->state));
        break;
    case WM_STATECODE_MPEND_IND:
        break;
    }
}

/* Starts the parent's key sharing. */
BOOL WH_StateInStartParentKeyShare(void) {
    int result;
    Wh_SetState(WH_SYSSTATE_KEYSHARING);
    result = WM_StartKeySharing(&data_021922e0, SHARING_PORT);
    if (result == WM_ERRCODE_SUCCESS) return TRUE;
    Wh_SetError(result);
    return FALSE;
}

/* Ends the parent's key sharing. */
BOOL Wh_EndParentKeyShare(void) {
    int result = WM_EndKeySharing(&data_021922e0);
    if (result != WM_ERRCODE_SUCCESS) {
        Wh_SetError(result);
        return FALSE;
    }
    if (!WH_StateInEndParentMP()) {
        LOG((data_020c6578));
        Wh_Reset();
        return FALSE;
    }
    return TRUE;
}

/* Ends the parent's exchange of packets. */
BOOL WH_StateInEndParentMP(void) {
    int result;
    Wh_SetState(WH_SYSSTATE_BUSY);
    result = WM_EndMP(Wh_OnParentPacketsEnded);
    if (result == WM_ERRCODE_OPERATING) return TRUE;
    Wh_SetError(result);
    return FALSE;
}

void Wh_OnParentPacketsEnded(Callback *arg) {
    if (arg->error != WM_ERRCODE_SUCCESS) {
        Wh_SetError(arg->error);
        Wh_Reset();
        return;
    }
    if (WH_StateInEndParent()) return;
    LOG((data_020c6598));
    Wh_Reset();
}

/* Ends the parent. */
BOOL WH_StateInEndParent(void) {
    int result = WM_EndParent(Wh_OnParentEnded);
    if (result == WM_ERRCODE_OPERATING) return TRUE;
    Wh_SetError(result);
    return FALSE;
}

void Wh_OnParentEnded(Callback *arg) {
    if (arg->error != WM_ERRCODE_SUCCESS) {
        Wh_SetError(arg->error);
        return;
    }
    Wh_SetState(WH_SYSSTATE_IDLE);
}

/* Looks for parents, on one channel or on all of them. */
BOOL Wh_StartScan(void (*callback)(void *parent), const u16 *mac, u16 channel) {
    STOP_UNLESS(sState == WH_SYSSTATE_IDLE);
    Wh_SetState(WH_SYSSTATE_SCANNING);
    sOnParentFound = callback;
    sWantedChannel = channel;
    data_02191fc0.channel = 0;
    gWhConnectToFirst = FALSE;
    data_02191fc0.wantedMac[2] = mac[2];
    data_02191fc0.wantedMac[1] = mac[1];
    data_02191fc0.wantedMac[0] = mac[0];
    if (!Wh_ScanNextChannel()) {
        Wh_SetState(WH_SYSSTATE_ERROR);
        return FALSE;
    }
    return TRUE;
}

/* Scans the next channel allowed. */
BOOL Wh_ScanNextChannel(void) {
    int result;
    int channels;
    STOP_UNLESS(sState == WH_SYSSTATE_SCANNING);
    channels = WM_GetAllowedChannel();
    if (channels == CHANNELS_RADIO_OFF) {
        Wh_SetError(WM_ERRCODE_ILLEGAL_STATE);
        return FALSE;
    }
    if (channels == 0) {
        Wh_SetError(WH_ERRCODE_NO_RADIO);
        return FALSE;
    }
    if (sWantedChannel == 0) {
        while (TRUE) {
            data_02191fc0.channel++;
            if (data_02191fc0.channel > 16) data_02191fc0.channel = 1;
            if (channels & (1 << (data_02191fc0.channel - 1))) break;
        }
    } else {
        data_02191fc0.channel = sWantedChannel;
    }
    data_02191fc0.timePerChannel = WM_GetDispersionScanPeriod();
    data_02191fc0.foundParent = &data_02192020;
    result = WM_StartScan(WH_StateOutStartScan, &data_02191fc0);
    if (result != WM_ERRCODE_OPERATING) {
        Wh_SetError(result);
        return FALSE;
    }
    return TRUE;
}

void WH_StateOutStartScan(ScanCallback *arg) {
    if (arg->error != WM_ERRCODE_SUCCESS) {
        Wh_SetError(arg->error);
        Wh_SetState(WH_SYSSTATE_ERROR);
        return;
    }
    if (sState != WH_SYSSTATE_SCANNING) {
        if (!Wh_EndScan()) Wh_SetState(WH_SYSSTATE_ERROR);
        return;
    }
    switch (arg->state) {
    case WM_STATECODE_SCAN_START:
        return;
    case WM_STATECODE_PARENT_NOT_FOUND:
        break;
    case WM_STATECODE_PARENT_FOUND:
        LOG((data_020c65e4, arg->mac[0], arg->mac[1], arg->mac[2], arg->mac[3], arg->mac[4], arg->mac[5]));
        DC_InvalidateRange(&data_02192020, 0xc0);
        if (sReportPictochat && func_020a6924(&data_02192020)) {
            LOG((data_020c661c));
            if (sOnParentFound) sOnParentFound(&data_02192020);
            break;
        }
        if (!hasGameInfo(arg)
            || (arg->gameGroup != data_02191fe0.gameGroup && arg->gameGroup != OTHER_GAME_GROUP)) {
            LOG((data_020c6634));
            break;
        }
        if ((arg->infoFlags & 3) != 1) {
            LOG((data_020c664c));
            break;
        }
        LOG((data_020c6660));
        if (sOnParentFound) sOnParentFound(&data_02192020);
        if (gWhConnectToFirst) {
            if (!Wh_EndScan()) Wh_SetState(WH_SYSSTATE_ERROR);
            return;
        }
        break;
    }
    if (!Wh_ScanNextChannel()) Wh_SetState(WH_SYSSTATE_ERROR);
}

BOOL Wh_StopScan(void) {
    if (sState != WH_SYSSTATE_SCANNING) return FALSE;
    Wh_SetState(WH_SYSSTATE_BUSY);
    return TRUE;
}

/* Ends the scan. */
BOOL Wh_EndScan(void) {
    int result = WM_EndScan(WH_StateOutEndScan);
    if (result == WM_ERRCODE_OPERATING) return TRUE;
    Wh_SetError(result);
    return FALSE;
}

void WH_StateOutEndScan(Callback *arg) {
    if (arg->error != WM_ERRCODE_SUCCESS) {
        Wh_SetError(arg->error);
        return;
    }
    Wh_SetState(WH_SYSSTATE_IDLE);
    if (!gWhConnectToFirst) return;
    if (sMakeChildKey != 0) {
        if (!Wh_SetChildKey()) Wh_SetState(WH_SYSSTATE_ERROR);
    } else if (!WH_StateInStartChild()) {
        LOG((data_020c6670));
        Wh_SetState(WH_SYSSTATE_ERROR);
    }
}

/* Sets the key of the child. */
BOOL Wh_SetChildKey(void) {
    int result;
    u16 mode;
    Wh_SetState(WH_SYSSTATE_BUSY);
    mode = sMakeChildKey(data_02191fa0, &data_02192020);
    result = WM_SetWEPKey(WH_StateOutSetChildWEPKey, mode, data_02191fa0);
    if (result == WM_ERRCODE_OPERATING) return TRUE;
    Wh_SetError(result);
    Wh_SetState(WH_SYSSTATE_ERROR);
    return FALSE;
}

void WH_StateOutSetChildWEPKey(Callback *arg) {
    if (arg->error != WM_ERRCODE_SUCCESS) {
        Wh_SetError(arg->error);
        Wh_SetState(WH_SYSSTATE_ERROR);
        return;
    }
    if (WH_StateInStartChild()) return;
    LOG((data_020c6698));
    Wh_SetState(WH_SYSSTATE_ERROR);
}

/* Connects to the parent found. */
BOOL WH_StateInStartChild(void) {
    int result;
    if (sState == WH_SYSSTATE_CONNECTED || sState == WH_SYSSTATE_KEYSHARING || sState == WH_SYSSTATE_DATASHARING) {
        LOG((data_020c66c8));
        return TRUE;
    }
    Wh_SetState(WH_SYSSTATE_BUSY);
    result = WM_StartConnectEx(Wh_OnChildEvent, &data_02192020, 0, TRUE, sMakeChildKey != 0 ? 1 : 0);
    if (result == WM_ERRCODE_OPERATING) return TRUE;
    Wh_SetError(result);
    return FALSE;
}

void Wh_OnChildEvent(ChildCallback *arg) {
    if (arg->error != WM_ERRCODE_SUCCESS) {
        Wh_SetError(arg->error);
        if (arg->error == WM_ERRCODE_OVER_MAX_ENTRY) {
            Wh_SetState(WH_SYSSTATE_ERROR);
        } else if (arg->error == WM_ERRCODE_NO_ENTRY) {
            Wh_SetState(WH_SYSSTATE_ERROR);
        } else if (arg->error == WM_ERRCODE_FAILED) {
            Wh_SetState(WH_SYSSTATE_CONNECT_FAIL);
        } else {
            Wh_SetState(WH_SYSSTATE_ERROR);
        }
        return;
    }
    if (arg->state == WM_STATECODE_BEACON_LOST) return;
    if (arg->state == WM_STATECODE_CONNECTED) {
        LOG((data_020c66f4));
        Wh_SetState(WH_SYSSTATE_CONNECTED);
        if (!WH_StateInStartChildMP()) {
            LOG((data_020c6708));
            Wh_SetState(WH_SYSSTATE_BUSY);
        } else {
            sOwnAid = arg->aid;
        }
        return;
    }
    if (arg->state == WM_STATECODE_CONNECT_START) return;
    if (arg->state == WM_STATECODE_DISCONNECTED) {
        LOG((data_020c6728));
        Wh_SetError(WH_ERRCODE_DISCONNECTED);
        Wh_SetState(WH_SYSSTATE_ERROR);
        return;
    }
    if (arg->state == WM_STATECODE_DISCONNECTED_FROM_MYSELF) return;
    LOG((data_020c6744, arg->state, Wh_GetEventName(arg->state)));
    Wh_SetState(WH_SYSSTATE_ERROR);
}

/* Starts the child's exchange of packets. */
BOOL WH_StateInStartChildMP(void) {
    int result = WM_StartMP(WH_StateOutStartChildMP, data_02193380, sReceiveBytes, data_02193320, sSendBytes, 1);
    if (result == WM_ERRCODE_OPERATING) return TRUE;
    Wh_SetError(result);
    return FALSE;
}

void WH_StateOutStartChildMP(MPCallback *arg) {
    int result;
    if (arg->error != WM_ERRCODE_SUCCESS) {
        if (arg->error == WM_ERRCODE_SEND_FAILED || arg->error == 9 || arg->error == 13) return;
        Wh_SetError(arg->error);
        Wh_Reset();
        return;
    }
    switch (arg->state) {
    case WM_STATECODE_MP_START:
        if (sRole == ROLE_KEY_CHILD) {
            if (sState == WH_SYSSTATE_KEYSHARING) return;
            if (sState == WH_SYSSTATE_CONNECTED) {
                if (WH_StateInStartChildKeyShare()) return;
                LOG((data_020c675c));
                WH_Finalize();
                return;
            }
        } else if (sRole == ROLE_DATA_CHILD) {
            u16 aids = 3;      /* the parent and one child */
            result = WM_StartDataSharing(&data_02192b00, SHARING_PORT, aids, 16, TRUE);
            if (result != WM_ERRCODE_SUCCESS) {
                Wh_SetError(result);
                WH_Finalize();
                return;
            }
            LOG((data_020c6784));
            Wh_SetState(WH_SYSSTATE_DATASHARING);
            return;
        }
        Wh_SetState(WH_SYSSTATE_CONNECTED);
        return;
    case WM_STATECODE_MPEND_IND:
    default:
        LOG((data_020c6530, arg->state));
        return;
    case WM_STATECODE_MP_IND:
    case WM_STATECODE_MPACK_IND:
        return;
    }
}

/* Starts the child's key sharing. */
BOOL WH_StateInStartChildKeyShare(void) {
    int result;
    if (sState == WH_SYSSTATE_KEYSHARING) return TRUE;
    if (sState != WH_SYSSTATE_CONNECTED) return FALSE;
    Wh_SetState(WH_SYSSTATE_KEYSHARING);
    result = WM_StartKeySharing(&data_021922e0, SHARING_PORT);
    if (result == WM_ERRCODE_SUCCESS) return TRUE;
    Wh_SetError(result);
    return FALSE;
}

/* Ends the child's key sharing. */
BOOL Wh_EndChildKeyShare(void) {
    int result;
    if (sState != WH_SYSSTATE_KEYSHARING) return FALSE;
    Wh_SetState(WH_SYSSTATE_BUSY);
    result = WM_EndKeySharing(&data_021922e0);
    if (result != WM_ERRCODE_SUCCESS) {
        Wh_SetError(result);
        return FALSE;
    }
    if (!Wh_EndChildPackets()) return FALSE;
    return TRUE;
}

/* Ends the child's exchange of packets. */
BOOL Wh_EndChildPackets(void) {
    int result;
    Wh_SetState(WH_SYSSTATE_BUSY);
    result = WM_EndMP(Wh_OnChildPacketsEnded);
    if (result == WM_ERRCODE_OPERATING) return TRUE;
    Wh_SetError(result);
    return FALSE;
}

void Wh_OnChildPacketsEnded(Callback *arg) {
    if (arg->error != WM_ERRCODE_SUCCESS) {
        Wh_SetError(arg->error);
        WH_Finalize();
        return;
    }
    if (Wh_LeaveParent()) return;
    Wh_SetState(WH_SYSSTATE_ERROR);
}

/* Leaves the parent. */
BOOL Wh_LeaveParent(void) {
    int result;
    Wh_SetState(WH_SYSSTATE_BUSY);
    result = WM_Disconnect(Wh_OnParentLeft, 0);
    if (result == WM_ERRCODE_OPERATING) return TRUE;
    Wh_SetError(result);
    Wh_Reset();
    return FALSE;
}

void Wh_OnParentLeft(Callback *arg) {
    if (arg->error != WM_ERRCODE_SUCCESS) {
        Wh_SetError(arg->error);
        return;
    }
    Wh_SetState(WH_SYSSTATE_IDLE);
}

BOOL Wh_StartReset(void) {
    int result;
    Wh_SetState(WH_SYSSTATE_BUSY);
    result = WM_Reset(Wh_OnReset);
    if (result == WM_ERRCODE_OPERATING) return TRUE;
    Wh_SetError(result);
    return FALSE;
}

void Wh_OnReset(Callback *arg) {
    if (arg->error != WM_ERRCODE_SUCCESS) {
        Wh_SetState(WH_SYSSTATE_ERROR);
        Wh_SetError(arg->error);
        return;
    }
    Wh_SetState(WH_SYSSTATE_IDLE);
}

/* Sends data, then tells the caller whether that worked. */
BOOL WH_StateInSetMPData(const void *data, int size, void (*done)(BOOL ok)) {
    int result;
    DC_FlushRange(data_02193320, sSendBytes);
    result = WM_SetMPDataToPortEx(Wh_OnDataSent, done, data, size, 0xffff, PACKET_PORT, 2);
    if (result != WM_ERRCODE_OPERATING) {
        LOG((data_020c67b8, Wh_GetErrorName(result)));
        return FALSE;
    }
    return TRUE;
}

void Wh_OnDataSent(SendCallback *arg) {
    if (arg->error != WM_ERRCODE_SUCCESS && arg->error != WM_ERRCODE_SEND_FAILED) {
        Wh_SetError(arg->error);
        return;
    }
    if (arg->done != 0) arg->done(arg->error == WM_ERRCODE_SUCCESS ? TRUE : FALSE);
}

void Wh_OnPortEvent(PortCallback *arg) {
    if (arg->error != WM_ERRCODE_SUCCESS) {
        Wh_SetError(arg->error);
        return;
    }
    if (sOnReceive != 0) {
        if (arg->state == WM_STATECODE_PORT_RECV) {
            sOnReceive(arg->aid, arg->data, arg->length);
        } else if (arg->state == WM_STATECODE_DISCONNECTED) {
            sOnReceive(arg->aid, 0, 0);
        }
    }
}

void Wh_OnEnded(Callback *arg) {
    if (arg->error != WM_ERRCODE_SUCCESS) {
        Wh_SetState(WH_SYSSTATE_FATAL);
        return;
    }
    Wh_SetState(WH_SYSSTATE_STOP);
}

void Wh_SetGameGroup(u32 gameGroup) {
    data_02191fe0.gameGroup = gameGroup;
}

void Wh_SetLog(TraceFunc callback) {
    int irq = OS_DisableIrq();
    sLog = callback;
    OS_RestoreIrq(irq);
}

u16 Wh_GetPresentPlayers(void) {
    return sPresentAids;
}

int Wh_GetState(void) {
    return sState;
}

int Wh_GetRole(void) {
    return sRole;
}

void func_0202048c(void *parent) {
}

/* Measures how busy the channels are. */
BOOL Wh_MeasureChannels(void) {
    u16 mac[3];
    int result;
    u32 seed;
    func_02093a20((u8 *)mac);
    seed = *(u32 *)0x027ffc3c;     /* frames since the start */
    seed = mac[0] + seed + mac[1] + mac[2];
    sRandom = seed * 69069 + 12345;
    sBestChannel = 0;
    sLowestLoad = 101;
    Wh_SetState(WH_SYSSTATE_BUSY);
    result = Wh_MeasureNextChannel(1);
    if (result == NO_CHANNEL_LEFT) {
        Wh_SetError(NO_CHANNEL_LEFT);
        Wh_SetState(WH_SYSSTATE_ERROR);
        return FALSE;
    }
    if (result == WM_ERRCODE_OPERATING) return TRUE;
    Wh_SetError(result);
    Wh_SetState(WH_SYSSTATE_ERROR);
    return FALSE;
}

/* Measures the next channel allowed, from the one given. */
int Wh_MeasureNextChannel(int channel) {
    int channels = WM_GetAllowedChannel();
    if (channels == CHANNELS_RADIO_OFF) {
        Wh_SetError(WM_ERRCODE_ILLEGAL_STATE);
        Wh_SetState(WH_SYSSTATE_ERROR);
        return WM_ERRCODE_ILLEGAL_STATE;
    }
    if (channels == 0) {
        Wh_SetError(WH_ERRCODE_NO_RADIO);
        Wh_SetState(WH_SYSSTATE_ERROR);
        return NO_CHANNEL_LEFT;
    }
    while (!(channels & (1 << (channel - 1)))) {
        channel = (u16)(channel + 1);
        if ((u32)channel > 16) return NO_CHANNEL_LEFT;
    }
    return (u16)Wh_StartMeasuring(Wh_OnChannelMeasured, channel);
}

void Wh_OnChannelMeasured(MeasureCallback *arg) {
    int result;
    u16 load, channel;
    if (arg->error != WM_ERRCODE_SUCCESS) {
        Wh_SetError(arg->error);
        Wh_SetState(WH_SYSSTATE_ERROR);
        return;
    }
    LOG((data_020c67dc, arg->channel, arg->load));
    load = arg->load;
    channel = arg->channel;
    if (sLowestLoad > load) {
        sLowestLoad = load;
        sQuietChannels = 1 << (channel - 1);
    } else if (sLowestLoad == load) {
        sQuietChannels |= 1 << (channel - 1);
    }
    result = Wh_MeasureNextChannel((u16)(channel + 1));
    if (result == NO_CHANNEL_LEFT) {
        Wh_SetState(WH_SYSSTATE_MEASURECHANNEL);
        return;
    }
    if (result != WM_ERRCODE_OPERATING) Wh_SetState(WH_SYSSTATE_ERROR);
}

int Wh_StartMeasuring(void (*callback)(MeasureCallback *), int channel) {
    return WM_MeasureChannel(callback, 3, 17, channel, 30);
}

/* The channel that was least busy. */
u16 Wh_ChooseChannel(void) {
    STOP_UNLESS(sState == WH_SYSSTATE_MEASURECHANNEL);
    Wh_SetState(WH_SYSSTATE_IDLE);
    sBestChannel = Wh_PickRandomChannel(sQuietChannels);
    LOG((data_020c67f8, sBestChannel));
    return sBestChannel;
}

/* One of the channels in the bitmap, by chance. */
short Wh_PickRandomChannel(u16 bitmap) {
    short i;
    short channel = 0;
    u16 count = 0;
    u16 pick;
    for (i = 0; i < 16; i++) {
        if (bitmap & (1 << i)) {
            channel = i + 1;
            count++;
        }
    }
    if (count <= 1) return channel;
    sRandom = sRandom * 69069 + 12345;
    pick = (count * (sRandom & 0xff)) >> 8;
    for (i = 0; i < 16; i++) {
        if (bitmap & 1) {
            if (pick == 0) return i + 1;
            pick--;
        }
        bitmap >>= 1;
    }
    return 0;
}

BOOL Wh_Init(void) {
    sReceiveBytes = 0;
    sSendBytes = 0;
    sOnReceive = 0;
    sOwnAid = 0;
    sPresentAids = 1;
    sFirstError = WM_ERRCODE_SUCCESS;
    data_02191fe0.beaconInfo = 0;
    data_02191fe0.beaconInfoSize = 0;
    sAcceptChild = 0;
    if (!Wh_StartManager()) return FALSE;
    return TRUE;
}

void Wh_OnIndication(Callback *arg) {
    if (arg->error == 8) {
        Wh_SetState(WH_SYSSTATE_ERROR);
        func_02093bfc();
    }
}

BOOL Wh_StartManager(void) {
    int result;
    Wh_SetState(WH_SYSSTATE_BUSY);
    result = WM_Initialize(data_02193440, Wh_OnManagerStarted, 0);
    if (result == WM_ERRCODE_OPERATING) return TRUE;
    Wh_SetError(result);
    Wh_SetState(WH_SYSSTATE_FATAL);
    return FALSE;
}

void Wh_OnManagerStarted(Callback *arg) {
    int result;
    if (arg->error != WM_ERRCODE_SUCCESS) {
        Wh_SetError(arg->error);
        Wh_SetState(WH_SYSSTATE_FATAL);
        return;
    }
    result = WM_SetIndCallback(Wh_OnIndication);
    if (result != WM_ERRCODE_SUCCESS) {
        Wh_SetError(result);
        Wh_SetState(WH_SYSSTATE_FATAL);
        return;
    }
    Wh_SetState(WH_SYSSTATE_IDLE);
}

/* Starts as parent. */
BOOL Wh_StartAsParent(int mode, u16 sessionId, u16 channel) {
    STOP_UNLESS(sState == WH_SYSSTATE_IDLE);
    sReceiveBytes = 0x80;
    sSendBytes = 0x20;
    LOG((data_020c65b4, sReceiveBytes));
    LOG((data_020c65cc, sSendBytes));
    sRole = mode;
    Wh_SetState(WH_SYSSTATE_BUSY);
    data_02191fe0.sessionId = sessionId;
    data_02191fe0.channel = channel;
    data_02191fe0.beaconInterval = WM_GetDispersionBeaconPeriod();
    data_02191fe0.parentPacketSize = 16;
    data_02191fe0.childPacketSize = 16;
    data_02191fe0.maxChildren = 1;
    data_02191fe0.unk16 = 0;
    data_02191fe0.unk12 = 0;
    data_02191fe0.openToChildren = 1;
    data_02191fe0.sharesKeys = mode == ROLE_KEY_PARENT ? 1 : 0;
    switch (mode) {
    case ROLE_PACKET_PARENT:
    case ROLE_KEY_PARENT:
    case ROLE_DATA_PARENT:
        return Wh_SetParentParameters();
    }
    LOG((data_020c6810, mode));
    return FALSE;
}

/* Starts as child of a parent found earlier. */
BOOL Wh_StartAsChild(int mode, const void *parent) {
    STOP_UNLESS(sState == WH_SYSSTATE_IDLE);
    sReceiveBytes = 0xc0;
    sSendBytes = 0x20;
    LOG((data_020c65b4, sReceiveBytes));
    LOG((data_020c65cc, sSendBytes));
    sRole = mode;
    Wh_SetState(WH_SYSSTATE_BUSY);
    switch (mode) {
    case ROLE_PACKET_CHILD:
    case ROLE_KEY_CHILD:
    case ROLE_DATA_CHILD:
        func_02094688(parent, &data_02192020, 0xc0);
        DC_FlushRange(&data_02192020, 0xc0);
        DC_WaitWriteBufferEmpty();
        if (sMakeChildKey != 0) return Wh_SetChildKey();
        return WH_StateInStartChild();
    }
    LOG((data_020c6810, mode));
    return FALSE;
}

void Wh_SetReceiver(ReceiveFunc callback) {
    sOnReceive = callback;
    if (WM_SetPortCallback(PACKET_PORT, Wh_OnPortEvent, 0) != WM_ERRCODE_SUCCESS) {
        Wh_SetState(WH_SYSSTATE_ERROR);
        LOG((data_020c682c));
    }
}

BOOL Wh_SendData(const void *data, int size, void (*done)(BOOL ok)) {
    return WH_StateInSetMPData(data, size, done);
}

void Wh_Reset(void) {
    if (!Wh_StartReset()) Wh_SetState(WH_SYSSTATE_FATAL);
}

/* Ends whatever is going on. */
void WH_Finalize(void) {
    if (sState == WH_SYSSTATE_IDLE) {
        LOG((data_020c6840));
        return;
    }
    LOG((data_020c685c, sState));
    if (sState != WH_SYSSTATE_KEYSHARING && sState != WH_SYSSTATE_DATASHARING && sState != WH_SYSSTATE_CONNECTED) {
        Wh_SetState(WH_SYSSTATE_BUSY);
        Wh_Reset();
        return;
    }
    Wh_SetState(WH_SYSSTATE_BUSY);
    switch (sRole) {
    case ROLE_KEY_CHILD:
        if (!Wh_EndChildKeyShare()) Wh_Reset();
        break;
    case ROLE_PACKET_CHILD:
    case ROLE_DATA_CHILD:
        if (!Wh_EndChildPackets()) Wh_Reset();
        break;
    case ROLE_KEY_PARENT:
        if (!Wh_EndParentKeyShare()) Wh_Reset();
        break;
    case ROLE_PACKET_PARENT:
    case ROLE_DATA_PARENT:
        if (!WH_StateInEndParentMP()) Wh_Reset();
        break;
    }
}

BOOL Wh_End(void) {
    STOP_UNLESS(sState == WH_SYSSTATE_IDLE);
    Wh_SetState(WH_SYSSTATE_BUSY);
    if (WM_End(Wh_OnEnded) == WM_ERRCODE_OPERATING) return TRUE;
    Wh_SetState(WH_SYSSTATE_ERROR);
    return FALSE;
}

void Wh_OnGameInfoSet(Callback *arg) {
    if (arg->error != WM_ERRCODE_SUCCESS) {
        Wh_SetError(arg->error);
        Wh_SetState(WH_SYSSTATE_ERROR);
    }
}

/* Sets the information that the parent sends out with its beacon. */
void Wh_SetGameInfo(const void *info, BOOL open) {
    MIi_CpuCopy16(info, data_02193340, 0x30);
    data_02191fe0.beaconInfo = data_02193340;
    data_02191fe0.beaconInfoSize = 0x30;
    if (sState != WH_SYSSTATE_CONNECTED) return;
    WM_SetGameInfo(Wh_OnGameInfoSet, data_02193340, 0x30, data_02191fe0.gameGroup, data_02191fe0.sessionId, open != 0 ? 1 : 0);
}
