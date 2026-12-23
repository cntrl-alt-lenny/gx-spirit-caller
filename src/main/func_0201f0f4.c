/* The wireless helper ("WH", after the names in its own messages): scanning,
 * connecting as parent or child, and sharing data or keys.
 *
 * One original file. Its variables are reached through the first of them,
 * data_02191f40, which only happens when the file defines them, and the
 * buffers are 32-byte aligned, as the wireless library asks. That alignment
 * also decides how the assertions compile. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int BOOL;

#define FALSE 0
#define TRUE 1
#define ATTRIBUTE_ALIGN(n) __attribute__((aligned(n)))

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
    WH_CONNECTMODE_MP_PARENT,
    WH_CONNECTMODE_MP_CHILD,
    WH_CONNECTMODE_KS_PARENT,
    WH_CONNECTMODE_KS_CHILD,
    WH_CONNECTMODE_DS_PARENT,
    WH_CONNECTMODE_DS_CHILD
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
    WH_ERRCODE_MAX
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
    WM_STATECODE_MAX
};

#define WH_CHANNEL_ALL_BUSY 24     /* no channel left to measure */
#define WH_DATA_PORT 14
#define WH_SHARE_PORT 13
#define WH_GAME_ID 0x53            /* the other group a child may join */
#define WM_RADIO_DISABLED 0x8000

typedef struct { u16 apiid, errcode; } Callback;
typedef struct { u16 apiid, errcode, state; } MPCallback;
typedef struct {
    u16 apiid, errcode;
    u8 pad4[4];
    u16 state;
    u8 pada[6];
    u16 aid;
} ParentCallback;
typedef struct {
    u16 apiid, errcode;
    u8 pad4[4];
    u16 state;
    u16 aid;
} ChildCallback;
typedef struct {
    u16 apiid, errcode;
    u8 pad4[4];
    u16 state;
    u8 mac[6];
    u8 pad10[0x26];
    u16 gameInfoLength, gameInfoMagic;
    u8 pad3a[2];
    u32 ggid;
    u8 pad40[3];
    u8 attribute;
} ScanCallback;
typedef struct {
    u16 apiid, errcode;
    u8 pad4[4];
    u16 channel, ratio;
} MeasureCallback;
typedef struct {
    u16 apiid, errcode, state, unk6, unk8, unka;
    void *data;
    u16 length, aid;
} PortCallback;
typedef struct {
    u16 apiid, errcode;
    u8 pad4[0x1c];
    void (*done)(BOOL ok);
} SendCallback;

typedef struct {
    void *scanBuf;
    u16 channel, maxChannelTime;
    u16 bssid[3];
    u16 unke[9];
} ScanParam;

typedef struct {
    void *userGameInfo;
    u16 userGameInfoLength, pad6;
    u32 ggid;
    u16 tgid, entryFlag, maxEntry, multiBootFlag, keySharing, continuous, beaconPeriod;
    u16 unk1a[12];
    u16 channel, parentMaxSize, childMaxSize;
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
extern void OS_RestoreIrq(int state);
extern void func_020928cc(void *start, u32 size);
extern void func_02092904(void *start, u32 size);
extern void DC_WaitWriteBufferEmpty(void);
extern void func_02093a20(u8 *mac);
extern void func_02093bfc(void);
extern void func_020944a4(const void *src, void *dst, u32 size);
extern void func_02094688(const void *src, void *dst, u32 size);
extern u16 func_0209e308(void);
extern u16 func_0209e3ac(void);
extern int func_0209e4f8(void);
extern int func_0209e7f0(int port, void (*callback)(PortCallback *), void *arg);
extern int func_0209e8d0(void (*callback)(Callback *));
extern int func_0209e91c(void (*callback)(Callback *), int aid);
extern int func_0209ea24(void (*callback)(ChildCallback *), void *parent, void *ssid, BOOL powerSave, u16 authentication);
extern int func_0209eb00(void (*callback)(Callback *));
extern int func_0209ecc8(void (*callback)(ScanCallback *), ScanParam *param);
extern int func_0209edc8(void (*callback)(Callback *));
extern int func_0209ee10(void (*callback)(ParentCallback *));
extern int func_0209eee0(void (*callback)(Callback *), ParentParam *param);
extern int func_0209efe8(void (*callback)(Callback *));
extern int func_0209f030(void (*callback)(Callback *));
extern int func_0209f070(void *buffer, void (*callback)(Callback *), int dma);
extern int func_0209f21c(void (*callback)(Callback *));
extern int func_0209f2a8(void (*callback)(SendCallback *), void *arg, const void *data, int size, int aids, int port, int priority);
extern int func_0209f404(void (*callback)(MPCallback *), void *recvBuffer, u16 recvSize, void *sendBuffer, u16 sendSize, u16 frequency);
extern int func_020a037c(SharingInfo *info, u32 port, u32 aids, int size, BOOL doubled);
extern int func_020a05f8(SharingInfo *info);
extern int func_020a0604(SharingInfo *info, u32 port);
extern int func_020a0630(void (*callback)(MeasureCallback *), int csMode, int threshold, int channel, int time);
extern int func_020a078c(void (*callback)(Callback *), void *info, int length, u32 ggid, u16 tgid, u8 attribute);
extern int func_020a08f4(void (*callback)(Callback *), int mode, void *key);
extern int func_020a6924(void *bss);

static u16 sMeasuredChannel = 0;
static u16 sChannelBusyRatio = 0;
u16 data_02191f40 = 0;             /* connect to the first parent found */
static u16 sConnectBitmap = 0;
static u16 sChannel = 0;
static u16 sChannelBitmap = 0;
static u16 sMyAid = 0;
static KeyFunc sParentKeyFunc = 0;
static int sSendBufferSize = 0;
static int sConnectMode = 0;
static BOOL (*sJudgeAcceptFunc)(ParentCallback *) = 0;
static TraceFunc sTraceFunc = 0;
static int sErrCode = 0;
static int sSysState = WH_SYSSTATE_STOP;
static u32 sRand = 0;
static void (*sScanFunc)(void *bss) = 0;
static int sRecvBufferSize = 0;
static BOOL sPictochatFlag = 0;
static KeyFunc sChildKeyFunc = 0;
static ReceiveFunc sReceiveFunc = 0;

u16 data_02191fa0[10] ATTRIBUTE_ALIGN(32) = { 0 };              /* the key of a connection */
ScanParam data_02191fc0 ATTRIBUTE_ALIGN(32) = { 0 };
ParentParam data_02191fe0 ATTRIBUTE_ALIGN(32) = { 0 };
ParentInfo data_02192020 ATTRIBUTE_ALIGN(32) = { 0 };                /* the parent found */
SharingInfo data_021922e0 ATTRIBUTE_ALIGN(32) = { 0 };               /* key sharing */
SharingInfo data_02192b00 ATTRIBUTE_ALIGN(32) = { 0 };               /* data sharing */
u8 data_02193320[0x20] ATTRIBUTE_ALIGN(32) = { 0 };             /* to send */
u8 data_02193340[0x40] ATTRIBUTE_ALIGN(32) = { 0 };             /* the user's game information */
u8 data_02193380[0xc0] ATTRIBUTE_ALIGN(32) = { 0 };             /* received */
u8 data_02193440[0xf00] ATTRIBUTE_ALIGN(32) = { 0 };            /* the library's work area */

static inline BOOL IsValidGameInfo(ScanCallback *arg) {
    BOOL valid = FALSE;
    if (arg->gameInfoLength >= 16) valid = arg->gameInfoMagic == 1;
    return valid;
}

#define WH_ASSERT(exp) ((void)((exp) || (func_02093bfc(), 0)))
#define WH_TRACE(args) if (sTraceFunc) sTraceFunc args

void func_0201f1f8(Callback *arg);
void func_0201f2bc(Callback *arg);
BOOL func_0201f25c(void);
BOOL func_0201f2f4(void);
void func_0201f34c(ParentCallback *arg);
BOOL func_0201f4d4(void);
void func_0201f568(MPCallback *arg);
BOOL func_0201f68c(void);
BOOL func_0201f724(void);
void func_0201f754(Callback *arg);
BOOL func_0201f7a4(void);
void func_0201f7cc(Callback *arg);
BOOL func_0201f874(void);
void func_0201f954(ScanCallback *arg);
BOOL func_0201fbb8(void);
void func_0201fbe0(Callback *arg);
BOOL func_0201fc6c(void);
void func_0201fccc(Callback *arg);
BOOL func_0201fd24(void);
void func_0201fdc4(ChildCallback *arg);
BOOL func_0201ff2c(void);
void func_0201ff98(MPCallback *arg);
BOOL func_020200d8(void);
BOOL func_02020188(void);
void func_020201b8(Callback *arg);
BOOL func_020201ec(void);
void func_02020224(Callback *arg);
BOOL func_02020248(void);
void func_02020278(Callback *arg);
void func_02020358(SendCallback *arg);
void func_02020398(PortCallback *arg);
void func_02020404(Callback *arg);
int func_02020550(int channel);
void func_020205ec(MeasureCallback *arg);
int func_020206b8(void (*callback)(MeasureCallback *), int channel);
short func_02020738(u16 bitmap);
void func_02020860(Callback *arg);
BOOL func_02020880(void);
void func_020208c4(Callback *arg);
void func_02020b84(void);
void func_02020ba0(void);
void func_02020ce0(Callback *arg);

char *func_0201f0f4(int code) {
    if (code >= 0 && (u32)code < WH_ERRCODE_MAX) return data_020c63bc[code];
    return data_020c6484;
}

char *func_0201f11c(u32 state) {
    if (state < WM_STATECODE_MAX) return data_020c6418[state];
    return data_020c6484;
}

/* Changes the state. */
void func_0201f138(int state) {
    WH_TRACE((data_020c6488, data_020c6390[sSysState]));
    sSysState = state;
    WH_TRACE((data_020c6490, data_020c6390[state]));
}

/* Keeps the first error. */
void func_0201f19c(int code) {
    if (sSysState == WH_SYSSTATE_ERROR || sSysState == WH_SYSSTATE_FATAL) return;
    sErrCode = code;
}

/* Sets the parameters of the parent. */
BOOL func_0201f1b8(void) {
    int result;
    func_0201f138(WH_SYSSTATE_BUSY);
    result = func_0209eee0(func_0201f1f8, &data_02191fe0);
    if (result == WM_ERRCODE_OPERATING) return TRUE;
    func_0201f19c(result);
    func_0201f138(WH_SYSSTATE_ERROR);
    return FALSE;
}

void func_0201f1f8(Callback *arg) {
    if (arg->errcode != WM_ERRCODE_SUCCESS) {
        func_0201f19c(arg->errcode);
        func_0201f138(WH_SYSSTATE_ERROR);
        return;
    }
    if (sParentKeyFunc != 0) {
        if (!func_0201f25c()) func_0201f138(WH_SYSSTATE_ERROR);
    } else {
        if (!func_0201f2f4()) func_0201f138(WH_SYSSTATE_ERROR);
    }
}

/* Sets the key of the parent. */
BOOL func_0201f25c(void) {
    int result;
    u16 mode;
    func_0201f138(WH_SYSSTATE_BUSY);
    mode = sParentKeyFunc(data_02191fa0, &data_02191fe0);
    result = func_020a08f4(func_0201f2bc, mode, data_02191fa0);
    if (result == WM_ERRCODE_OPERATING) return TRUE;
    func_0201f19c(result);
    func_0201f138(WH_SYSSTATE_ERROR);
    return FALSE;
}

void func_0201f2bc(Callback *arg) {
    if (arg->errcode != WM_ERRCODE_SUCCESS) {
        func_0201f19c(arg->errcode);
        func_0201f138(WH_SYSSTATE_ERROR);
        return;
    }
    if (!func_0201f2f4()) func_0201f138(WH_SYSSTATE_ERROR);
}

/* Starts the parent. */
BOOL func_0201f2f4(void) {
    int result;
    if (sSysState == WH_SYSSTATE_CONNECTED || sSysState == WH_SYSSTATE_KEYSHARING || sSysState == WH_SYSSTATE_DATASHARING)
        return TRUE;
    result = func_0209ee10(func_0201f34c);
    if (result != WM_ERRCODE_OPERATING) {
        func_0201f19c(result);
        return FALSE;
    }
    sMyAid = 0;
    sConnectBitmap = 1;
    return TRUE;
}

void func_0201f34c(ParentCallback *arg) {
    u16 bit = 1 << arg->aid;
    int result;
    if (arg->errcode != WM_ERRCODE_SUCCESS) {
        func_0201f19c(arg->errcode);
        func_0201f138(WH_SYSSTATE_ERROR);
        return;
    }
    switch (arg->state) {
    case WM_STATECODE_CONNECTED:
        WH_TRACE((data_020c6494, arg->aid));
        if (sJudgeAcceptFunc != 0 && !sJudgeAcceptFunc(arg)) {
            result = func_0209e91c(0, arg->aid);
            if (result == WM_ERRCODE_OPERATING) return;
            func_0201f19c(result);
            func_0201f138(WH_SYSSTATE_ERROR);
            return;
        }
        sConnectBitmap |= bit;
        return;
    case WM_STATECODE_DISCONNECTED:
        WH_TRACE((data_020c64c4, arg->aid));
        sConnectBitmap &= ~bit;
        return;
    case WM_STATECODE_DISCONNECTED_FROM_MYSELF:
        WH_TRACE((data_020c64f4, arg->aid));
        return;
    case WM_STATECODE_PARENT_START:
        if (!func_0201f4d4()) func_0201f138(WH_SYSSTATE_ERROR);
        return;
    case WM_STATECODE_BEACON_SENT:
        return;
    default:
        WH_TRACE((data_020c6530, arg->state));
        return;
    }
}

/* Starts the parent's exchange of packets. */
BOOL func_0201f4d4(void) {
    int result;
    if (sSysState == WH_SYSSTATE_CONNECTED || sSysState == WH_SYSSTATE_KEYSHARING || sSysState == WH_SYSSTATE_DATASHARING)
        return TRUE;
    func_0201f138(WH_SYSSTATE_CONNECTED);
    result = func_0209f404(func_0201f568, data_02193380, sRecvBufferSize, data_02193320, sSendBufferSize, 1);
    if (result == WM_ERRCODE_OPERATING) return TRUE;
    func_0201f19c(result);
    return FALSE;
}

void func_0201f568(MPCallback *arg) {
    int result;
    if (arg->errcode != WM_ERRCODE_SUCCESS) {
        func_0201f19c(arg->errcode);
        func_0201f138(WH_SYSSTATE_ERROR);
        return;
    }
    switch (arg->state) {
    case WM_STATECODE_MP_START:
        if (sConnectMode == WH_CONNECTMODE_KS_PARENT) {
            if (sSysState == WH_SYSSTATE_CONNECTED) {
                if (func_0201f68c()) return;
                WH_TRACE((data_020c6550));
                func_0201f138(WH_SYSSTATE_ERROR);
                return;
            } else if (sSysState == WH_SYSSTATE_KEYSHARING) {
                return;
            } else {
                /* not connected yet: that comes first (without this empty branch the code differs) */
            }
        } else if (sConnectMode == WH_CONNECTMODE_DS_PARENT) {
            u16 aids = 3;      /* the parent and one child */
            result = func_020a037c(&data_02192b00, WH_SHARE_PORT, aids, 16, TRUE);
            if (result != WM_ERRCODE_SUCCESS) {
                func_0201f19c(result);
                func_0201f138(WH_SYSSTATE_ERROR);
                return;
            }
            func_0201f138(WH_SYSSTATE_DATASHARING);
            return;
        }
        func_0201f138(WH_SYSSTATE_CONNECTED);
        return;
    case WM_STATECODE_MP_IND:
    case WM_STATECODE_MPACK_IND:
    default:
        WH_TRACE((data_020c6530, arg->state));
        break;
    case WM_STATECODE_MPEND_IND:
        break;
    }
}

/* Starts the parent's key sharing. */
BOOL func_0201f68c(void) {
    int result;
    func_0201f138(WH_SYSSTATE_KEYSHARING);
    result = func_020a0604(&data_021922e0, WH_SHARE_PORT);
    if (result == WM_ERRCODE_SUCCESS) return TRUE;
    func_0201f19c(result);
    return FALSE;
}

/* Ends the parent's key sharing. */
BOOL func_0201f6c0(void) {
    int result = func_020a05f8(&data_021922e0);
    if (result != WM_ERRCODE_SUCCESS) {
        func_0201f19c(result);
        return FALSE;
    }
    if (!func_0201f724()) {
        WH_TRACE((data_020c6578));
        func_02020b84();
        return FALSE;
    }
    return TRUE;
}

/* Ends the parent's exchange of packets. */
BOOL func_0201f724(void) {
    int result;
    func_0201f138(WH_SYSSTATE_BUSY);
    result = func_0209f21c(func_0201f754);
    if (result == WM_ERRCODE_OPERATING) return TRUE;
    func_0201f19c(result);
    return FALSE;
}

void func_0201f754(Callback *arg) {
    if (arg->errcode != WM_ERRCODE_SUCCESS) {
        func_0201f19c(arg->errcode);
        func_02020b84();
        return;
    }
    if (func_0201f7a4()) return;
    WH_TRACE((data_020c6598));
    func_02020b84();
}

/* Ends the parent. */
BOOL func_0201f7a4(void) {
    int result = func_0209edc8(func_0201f7cc);
    if (result == WM_ERRCODE_OPERATING) return TRUE;
    func_0201f19c(result);
    return FALSE;
}

void func_0201f7cc(Callback *arg) {
    if (arg->errcode != WM_ERRCODE_SUCCESS) {
        func_0201f19c(arg->errcode);
        return;
    }
    func_0201f138(WH_SYSSTATE_IDLE);
}

/* Looks for parents, on one channel or on all of them. */
BOOL func_0201f7f0(void (*callback)(void *bss), const u16 *mac, u16 channel) {
    WH_ASSERT(sSysState == WH_SYSSTATE_IDLE);
    func_0201f138(WH_SYSSTATE_SCANNING);
    sScanFunc = callback;
    sChannel = channel;
    data_02191fc0.channel = 0;
    data_02191f40 = FALSE;
    data_02191fc0.bssid[2] = mac[2];
    data_02191fc0.bssid[1] = mac[1];
    data_02191fc0.bssid[0] = mac[0];
    if (!func_0201f874()) {
        func_0201f138(WH_SYSSTATE_ERROR);
        return FALSE;
    }
    return TRUE;
}

/* Scans the next channel allowed. */
BOOL func_0201f874(void) {
    int result;
    int channels;
    WH_ASSERT(sSysState == WH_SYSSTATE_SCANNING);
    channels = func_0209e4f8();
    if (channels == WM_RADIO_DISABLED) {
        func_0201f19c(WM_ERRCODE_ILLEGAL_STATE);
        return FALSE;
    }
    if (channels == 0) {
        func_0201f19c(WH_ERRCODE_NO_RADIO);
        return FALSE;
    }
    if (sChannel == 0) {
        while (TRUE) {
            data_02191fc0.channel++;
            if (data_02191fc0.channel > 16) data_02191fc0.channel = 1;
            if (channels & (1 << (data_02191fc0.channel - 1))) break;
        }
    } else {
        data_02191fc0.channel = sChannel;
    }
    data_02191fc0.maxChannelTime = func_0209e308();
    data_02191fc0.scanBuf = &data_02192020;
    result = func_0209ecc8(func_0201f954, &data_02191fc0);
    if (result != WM_ERRCODE_OPERATING) {
        func_0201f19c(result);
        return FALSE;
    }
    return TRUE;
}

void func_0201f954(ScanCallback *arg) {
    if (arg->errcode != WM_ERRCODE_SUCCESS) {
        func_0201f19c(arg->errcode);
        func_0201f138(WH_SYSSTATE_ERROR);
        return;
    }
    if (sSysState != WH_SYSSTATE_SCANNING) {
        if (!func_0201fbb8()) func_0201f138(WH_SYSSTATE_ERROR);
        return;
    }
    switch (arg->state) {
    case WM_STATECODE_SCAN_START:
        return;
    case WM_STATECODE_PARENT_NOT_FOUND:
        break;
    case WM_STATECODE_PARENT_FOUND:
        WH_TRACE((data_020c65e4, arg->mac[0], arg->mac[1], arg->mac[2], arg->mac[3], arg->mac[4], arg->mac[5]));
        func_020928cc(&data_02192020, 0xc0);
        if (sPictochatFlag && func_020a6924(&data_02192020)) {
            WH_TRACE((data_020c661c));
            if (sScanFunc) sScanFunc(&data_02192020);
            break;
        }
        if (!IsValidGameInfo(arg)
            || (arg->ggid != data_02191fe0.ggid && arg->ggid != WH_GAME_ID)) {
            WH_TRACE((data_020c6634));
            break;
        }
        if ((arg->attribute & 3) != 1) {
            WH_TRACE((data_020c664c));
            break;
        }
        WH_TRACE((data_020c6660));
        if (sScanFunc) sScanFunc(&data_02192020);
        if (data_02191f40) {
            if (!func_0201fbb8()) func_0201f138(WH_SYSSTATE_ERROR);
            return;
        }
        break;
    }
    if (!func_0201f874()) func_0201f138(WH_SYSSTATE_ERROR);
}

BOOL func_0201fb8c(void) {
    if (sSysState != WH_SYSSTATE_SCANNING) return FALSE;
    func_0201f138(WH_SYSSTATE_BUSY);
    return TRUE;
}

/* Ends the scan. */
BOOL func_0201fbb8(void) {
    int result = func_0209eb00(func_0201fbe0);
    if (result == WM_ERRCODE_OPERATING) return TRUE;
    func_0201f19c(result);
    return FALSE;
}

void func_0201fbe0(Callback *arg) {
    if (arg->errcode != WM_ERRCODE_SUCCESS) {
        func_0201f19c(arg->errcode);
        return;
    }
    func_0201f138(WH_SYSSTATE_IDLE);
    if (!data_02191f40) return;
    if (sChildKeyFunc != 0) {
        if (!func_0201fc6c()) func_0201f138(WH_SYSSTATE_ERROR);
    } else if (!func_0201fd24()) {
        WH_TRACE((data_020c6670));
        func_0201f138(WH_SYSSTATE_ERROR);
    }
}

/* Sets the key of the child. */
BOOL func_0201fc6c(void) {
    int result;
    u16 mode;
    func_0201f138(WH_SYSSTATE_BUSY);
    mode = sChildKeyFunc(data_02191fa0, &data_02192020);
    result = func_020a08f4(func_0201fccc, mode, data_02191fa0);
    if (result == WM_ERRCODE_OPERATING) return TRUE;
    func_0201f19c(result);
    func_0201f138(WH_SYSSTATE_ERROR);
    return FALSE;
}

void func_0201fccc(Callback *arg) {
    if (arg->errcode != WM_ERRCODE_SUCCESS) {
        func_0201f19c(arg->errcode);
        func_0201f138(WH_SYSSTATE_ERROR);
        return;
    }
    if (func_0201fd24()) return;
    WH_TRACE((data_020c6698));
    func_0201f138(WH_SYSSTATE_ERROR);
}

/* Connects to the parent found. */
BOOL func_0201fd24(void) {
    int result;
    if (sSysState == WH_SYSSTATE_CONNECTED || sSysState == WH_SYSSTATE_KEYSHARING || sSysState == WH_SYSSTATE_DATASHARING) {
        WH_TRACE((data_020c66c8));
        return TRUE;
    }
    func_0201f138(WH_SYSSTATE_BUSY);
    result = func_0209ea24(func_0201fdc4, &data_02192020, 0, TRUE, sChildKeyFunc != 0 ? 1 : 0);
    if (result == WM_ERRCODE_OPERATING) return TRUE;
    func_0201f19c(result);
    return FALSE;
}

void func_0201fdc4(ChildCallback *arg) {
    if (arg->errcode != WM_ERRCODE_SUCCESS) {
        func_0201f19c(arg->errcode);
        if (arg->errcode == WM_ERRCODE_OVER_MAX_ENTRY) {
            func_0201f138(WH_SYSSTATE_ERROR);
        } else if (arg->errcode == WM_ERRCODE_NO_ENTRY) {
            func_0201f138(WH_SYSSTATE_ERROR);
        } else if (arg->errcode == WM_ERRCODE_FAILED) {
            func_0201f138(WH_SYSSTATE_CONNECT_FAIL);
        } else {
            func_0201f138(WH_SYSSTATE_ERROR);
        }
        return;
    }
    if (arg->state == WM_STATECODE_BEACON_LOST) return;
    if (arg->state == WM_STATECODE_CONNECTED) {
        WH_TRACE((data_020c66f4));
        func_0201f138(WH_SYSSTATE_CONNECTED);
        if (!func_0201ff2c()) {
            WH_TRACE((data_020c6708));
            func_0201f138(WH_SYSSTATE_BUSY);
        } else {
            sMyAid = arg->aid;
        }
        return;
    }
    if (arg->state == WM_STATECODE_CONNECT_START) return;
    if (arg->state == WM_STATECODE_DISCONNECTED) {
        WH_TRACE((data_020c6728));
        func_0201f19c(WH_ERRCODE_DISCONNECTED);
        func_0201f138(WH_SYSSTATE_ERROR);
        return;
    }
    if (arg->state == WM_STATECODE_DISCONNECTED_FROM_MYSELF) return;
    WH_TRACE((data_020c6744, arg->state, func_0201f11c(arg->state)));
    func_0201f138(WH_SYSSTATE_ERROR);
}

/* Starts the child's exchange of packets. */
BOOL func_0201ff2c(void) {
    int result = func_0209f404(func_0201ff98, data_02193380, sRecvBufferSize, data_02193320, sSendBufferSize, 1);
    if (result == WM_ERRCODE_OPERATING) return TRUE;
    func_0201f19c(result);
    return FALSE;
}

void func_0201ff98(MPCallback *arg) {
    int result;
    if (arg->errcode != WM_ERRCODE_SUCCESS) {
        if (arg->errcode == WM_ERRCODE_SEND_FAILED || arg->errcode == 9 || arg->errcode == 13) return;
        func_0201f19c(arg->errcode);
        func_02020b84();
        return;
    }
    switch (arg->state) {
    case WM_STATECODE_MP_START:
        if (sConnectMode == WH_CONNECTMODE_KS_CHILD) {
            if (sSysState == WH_SYSSTATE_KEYSHARING) return;
            if (sSysState == WH_SYSSTATE_CONNECTED) {
                if (func_020200d8()) return;
                WH_TRACE((data_020c675c));
                func_02020ba0();
                return;
            }
        } else if (sConnectMode == WH_CONNECTMODE_DS_CHILD) {
            u16 aids = 3;      /* the parent and one child */
            result = func_020a037c(&data_02192b00, WH_SHARE_PORT, aids, 16, TRUE);
            if (result != WM_ERRCODE_SUCCESS) {
                func_0201f19c(result);
                func_02020ba0();
                return;
            }
            WH_TRACE((data_020c6784));
            func_0201f138(WH_SYSSTATE_DATASHARING);
            return;
        }
        func_0201f138(WH_SYSSTATE_CONNECTED);
        return;
    case WM_STATECODE_MPEND_IND:
    default:
        WH_TRACE((data_020c6530, arg->state));
        return;
    case WM_STATECODE_MP_IND:
    case WM_STATECODE_MPACK_IND:
        return;
    }
}

/* Starts the child's key sharing. */
BOOL func_020200d8(void) {
    int result;
    if (sSysState == WH_SYSSTATE_KEYSHARING) return TRUE;
    if (sSysState != WH_SYSSTATE_CONNECTED) return FALSE;
    func_0201f138(WH_SYSSTATE_KEYSHARING);
    result = func_020a0604(&data_021922e0, WH_SHARE_PORT);
    if (result == WM_ERRCODE_SUCCESS) return TRUE;
    func_0201f19c(result);
    return FALSE;
}

/* Ends the child's key sharing. */
BOOL func_02020130(void) {
    int result;
    if (sSysState != WH_SYSSTATE_KEYSHARING) return FALSE;
    func_0201f138(WH_SYSSTATE_BUSY);
    result = func_020a05f8(&data_021922e0);
    if (result != WM_ERRCODE_SUCCESS) {
        func_0201f19c(result);
        return FALSE;
    }
    if (!func_02020188()) return FALSE;
    return TRUE;
}

/* Ends the child's exchange of packets. */
BOOL func_02020188(void) {
    int result;
    func_0201f138(WH_SYSSTATE_BUSY);
    result = func_0209f21c(func_020201b8);
    if (result == WM_ERRCODE_OPERATING) return TRUE;
    func_0201f19c(result);
    return FALSE;
}

void func_020201b8(Callback *arg) {
    if (arg->errcode != WM_ERRCODE_SUCCESS) {
        func_0201f19c(arg->errcode);
        func_02020ba0();
        return;
    }
    if (func_020201ec()) return;
    func_0201f138(WH_SYSSTATE_ERROR);
}

/* Leaves the parent. */
BOOL func_020201ec(void) {
    int result;
    func_0201f138(WH_SYSSTATE_BUSY);
    result = func_0209e91c(func_02020224, 0);
    if (result == WM_ERRCODE_OPERATING) return TRUE;
    func_0201f19c(result);
    func_02020b84();
    return FALSE;
}

void func_02020224(Callback *arg) {
    if (arg->errcode != WM_ERRCODE_SUCCESS) {
        func_0201f19c(arg->errcode);
        return;
    }
    func_0201f138(WH_SYSSTATE_IDLE);
}

BOOL func_02020248(void) {
    int result;
    func_0201f138(WH_SYSSTATE_BUSY);
    result = func_0209f030(func_02020278);
    if (result == WM_ERRCODE_OPERATING) return TRUE;
    func_0201f19c(result);
    return FALSE;
}

void func_02020278(Callback *arg) {
    if (arg->errcode != WM_ERRCODE_SUCCESS) {
        func_0201f138(WH_SYSSTATE_ERROR);
        func_0201f19c(arg->errcode);
        return;
    }
    func_0201f138(WH_SYSSTATE_IDLE);
}

/* Sends data, then tells the caller whether that worked. */
BOOL func_020202ac(const void *data, int size, void (*done)(BOOL ok)) {
    int result;
    func_02092904(data_02193320, sSendBufferSize);
    result = func_0209f2a8(func_02020358, done, data, size, 0xffff, WH_DATA_PORT, 2);
    if (result != WM_ERRCODE_OPERATING) {
        WH_TRACE((data_020c67b8, func_0201f0f4(result)));
        return FALSE;
    }
    return TRUE;
}

void func_02020358(SendCallback *arg) {
    if (arg->errcode != WM_ERRCODE_SUCCESS && arg->errcode != WM_ERRCODE_SEND_FAILED) {
        func_0201f19c(arg->errcode);
        return;
    }
    if (arg->done != 0) arg->done(arg->errcode == WM_ERRCODE_SUCCESS ? TRUE : FALSE);
}

void func_02020398(PortCallback *arg) {
    if (arg->errcode != WM_ERRCODE_SUCCESS) {
        func_0201f19c(arg->errcode);
        return;
    }
    if (sReceiveFunc != 0) {
        if (arg->state == WM_STATECODE_PORT_RECV) {
            sReceiveFunc(arg->aid, arg->data, arg->length);
        } else if (arg->state == WM_STATECODE_DISCONNECTED) {
            sReceiveFunc(arg->aid, 0, 0);
        }
    }
}

void func_02020404(Callback *arg) {
    if (arg->errcode != WM_ERRCODE_SUCCESS) {
        func_0201f138(WH_SYSSTATE_FATAL);
        return;
    }
    func_0201f138(WH_SYSSTATE_STOP);
}

void func_0202042c(u32 ggid) {
    data_02191fe0.ggid = ggid;
}

void func_0202043c(TraceFunc callback) {
    int irq = OS_DisableIrq();
    sTraceFunc = callback;
    OS_RestoreIrq(irq);
}

u16 func_0202045c(void) {
    return sConnectBitmap;
}

int func_0202046c(void) {
    return sSysState;
}

int func_0202047c(void) {
    return sConnectMode;
}

void func_0202048c(void *bss) {
}

/* Measures how busy the channels are. */
BOOL func_02020490(void) {
    u16 mac[3];
    int result;
    u32 seed;
    func_02093a20((u8 *)mac);
    seed = *(u32 *)0x027ffc3c;     /* frames since the start */
    seed = mac[0] + seed + mac[1] + mac[2];
    sRand = seed * 69069 + 12345;
    sMeasuredChannel = 0;
    sChannelBusyRatio = 101;
    func_0201f138(WH_SYSSTATE_BUSY);
    result = func_02020550(1);
    if (result == WH_CHANNEL_ALL_BUSY) {
        func_0201f19c(WH_CHANNEL_ALL_BUSY);
        func_0201f138(WH_SYSSTATE_ERROR);
        return FALSE;
    }
    if (result == WM_ERRCODE_OPERATING) return TRUE;
    func_0201f19c(result);
    func_0201f138(WH_SYSSTATE_ERROR);
    return FALSE;
}

/* Measures the next channel allowed, from the one given. */
int func_02020550(int channel) {
    int channels = func_0209e4f8();
    if (channels == WM_RADIO_DISABLED) {
        func_0201f19c(WM_ERRCODE_ILLEGAL_STATE);
        func_0201f138(WH_SYSSTATE_ERROR);
        return WM_ERRCODE_ILLEGAL_STATE;
    }
    if (channels == 0) {
        func_0201f19c(WH_ERRCODE_NO_RADIO);
        func_0201f138(WH_SYSSTATE_ERROR);
        return WH_CHANNEL_ALL_BUSY;
    }
    while (!(channels & (1 << (channel - 1)))) {
        channel = (u16)(channel + 1);
        if ((u32)channel > 16) return WH_CHANNEL_ALL_BUSY;
    }
    return (u16)func_020206b8(func_020205ec, channel);
}

void func_020205ec(MeasureCallback *arg) {
    int result;
    u16 ratio, channel;
    if (arg->errcode != WM_ERRCODE_SUCCESS) {
        func_0201f19c(arg->errcode);
        func_0201f138(WH_SYSSTATE_ERROR);
        return;
    }
    WH_TRACE((data_020c67dc, arg->channel, arg->ratio));
    ratio = arg->ratio;
    channel = arg->channel;
    if (sChannelBusyRatio > ratio) {
        sChannelBusyRatio = ratio;
        sChannelBitmap = 1 << (channel - 1);
    } else if (sChannelBusyRatio == ratio) {
        sChannelBitmap |= 1 << (channel - 1);
    }
    result = func_02020550((u16)(channel + 1));
    if (result == WH_CHANNEL_ALL_BUSY) {
        func_0201f138(WH_SYSSTATE_MEASURECHANNEL);
        return;
    }
    if (result != WM_ERRCODE_OPERATING) func_0201f138(WH_SYSSTATE_ERROR);
}

int func_020206b8(void (*callback)(MeasureCallback *), int channel) {
    return func_020a0630(callback, 3, 17, channel, 30);
}

/* The channel that was least busy. */
u16 func_020206d8(void) {
    WH_ASSERT(sSysState == WH_SYSSTATE_MEASURECHANNEL);
    func_0201f138(WH_SYSSTATE_IDLE);
    sMeasuredChannel = func_02020738(sChannelBitmap);
    WH_TRACE((data_020c67f8, sMeasuredChannel));
    return sMeasuredChannel;
}

/* One of the channels in the bitmap, by chance. */
short func_02020738(u16 bitmap) {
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
    sRand = sRand * 69069 + 12345;
    pick = (count * (sRand & 0xff)) >> 8;
    for (i = 0; i < 16; i++) {
        if (bitmap & 1) {
            if (pick == 0) return i + 1;
            pick--;
        }
        bitmap >>= 1;
    }
    return 0;
}

BOOL func_02020814(void) {
    sRecvBufferSize = 0;
    sSendBufferSize = 0;
    sReceiveFunc = 0;
    sMyAid = 0;
    sConnectBitmap = 1;
    sErrCode = WM_ERRCODE_SUCCESS;
    data_02191fe0.userGameInfo = 0;
    data_02191fe0.userGameInfoLength = 0;
    sJudgeAcceptFunc = 0;
    if (!func_02020880()) return FALSE;
    return TRUE;
}

void func_02020860(Callback *arg) {
    if (arg->errcode == 8) {
        func_0201f138(WH_SYSSTATE_ERROR);
        func_02093bfc();
    }
}

BOOL func_02020880(void) {
    int result;
    func_0201f138(WH_SYSSTATE_BUSY);
    result = func_0209f070(data_02193440, func_020208c4, 0);
    if (result == WM_ERRCODE_OPERATING) return TRUE;
    func_0201f19c(result);
    func_0201f138(WH_SYSSTATE_FATAL);
    return FALSE;
}

void func_020208c4(Callback *arg) {
    int result;
    if (arg->errcode != WM_ERRCODE_SUCCESS) {
        func_0201f19c(arg->errcode);
        func_0201f138(WH_SYSSTATE_FATAL);
        return;
    }
    result = func_0209e8d0(func_02020860);
    if (result != WM_ERRCODE_SUCCESS) {
        func_0201f19c(result);
        func_0201f138(WH_SYSSTATE_FATAL);
        return;
    }
    func_0201f138(WH_SYSSTATE_IDLE);
}

/* Starts as parent. */
BOOL func_02020914(int mode, u16 tgid, u16 channel) {
    WH_ASSERT(sSysState == WH_SYSSTATE_IDLE);
    sRecvBufferSize = 0x80;
    sSendBufferSize = 0x20;
    WH_TRACE((data_020c65b4, sRecvBufferSize));
    WH_TRACE((data_020c65cc, sSendBufferSize));
    sConnectMode = mode;
    func_0201f138(WH_SYSSTATE_BUSY);
    data_02191fe0.tgid = tgid;
    data_02191fe0.channel = channel;
    data_02191fe0.beaconPeriod = func_0209e3ac();
    data_02191fe0.parentMaxSize = 16;
    data_02191fe0.childMaxSize = 16;
    data_02191fe0.maxEntry = 1;
    data_02191fe0.continuous = 0;
    data_02191fe0.multiBootFlag = 0;
    data_02191fe0.entryFlag = 1;
    data_02191fe0.keySharing = mode == WH_CONNECTMODE_KS_PARENT ? 1 : 0;
    switch (mode) {
    case WH_CONNECTMODE_MP_PARENT:
    case WH_CONNECTMODE_KS_PARENT:
    case WH_CONNECTMODE_DS_PARENT:
        return func_0201f1b8();
    }
    WH_TRACE((data_020c6810, mode));
    return FALSE;
}

/* Starts as child of a parent found earlier. */
BOOL func_02020a24(int mode, const void *bss) {
    WH_ASSERT(sSysState == WH_SYSSTATE_IDLE);
    sRecvBufferSize = 0xc0;
    sSendBufferSize = 0x20;
    WH_TRACE((data_020c65b4, sRecvBufferSize));
    WH_TRACE((data_020c65cc, sSendBufferSize));
    sConnectMode = mode;
    func_0201f138(WH_SYSSTATE_BUSY);
    switch (mode) {
    case WH_CONNECTMODE_MP_CHILD:
    case WH_CONNECTMODE_KS_CHILD:
    case WH_CONNECTMODE_DS_CHILD:
        func_02094688(bss, &data_02192020, 0xc0);
        func_02092904(&data_02192020, 0xc0);
        DC_WaitWriteBufferEmpty();
        if (sChildKeyFunc != 0) return func_0201fc6c();
        return func_0201fd24();
    }
    WH_TRACE((data_020c6810, mode));
    return FALSE;
}

void func_02020b24(ReceiveFunc callback) {
    sReceiveFunc = callback;
    if (func_0209e7f0(WH_DATA_PORT, func_02020398, 0) != WM_ERRCODE_SUCCESS) {
        func_0201f138(WH_SYSSTATE_ERROR);
        WH_TRACE((data_020c682c));
    }
}

BOOL func_02020b78(const void *data, int size, void (*done)(BOOL ok)) {
    return func_020202ac(data, size, done);
}

void func_02020b84(void) {
    if (!func_02020248()) func_0201f138(WH_SYSSTATE_FATAL);
}

/* Ends whatever is going on. */
void func_02020ba0(void) {
    if (sSysState == WH_SYSSTATE_IDLE) {
        WH_TRACE((data_020c6840));
        return;
    }
    WH_TRACE((data_020c685c, sSysState));
    if (sSysState != WH_SYSSTATE_KEYSHARING && sSysState != WH_SYSSTATE_DATASHARING && sSysState != WH_SYSSTATE_CONNECTED) {
        func_0201f138(WH_SYSSTATE_BUSY);
        func_02020b84();
        return;
    }
    func_0201f138(WH_SYSSTATE_BUSY);
    switch (sConnectMode) {
    case WH_CONNECTMODE_KS_CHILD:
        if (!func_02020130()) func_02020b84();
        break;
    case WH_CONNECTMODE_MP_CHILD:
    case WH_CONNECTMODE_DS_CHILD:
        if (!func_02020188()) func_02020b84();
        break;
    case WH_CONNECTMODE_KS_PARENT:
        if (!func_0201f6c0()) func_02020b84();
        break;
    case WH_CONNECTMODE_MP_PARENT:
    case WH_CONNECTMODE_DS_PARENT:
        if (!func_0201f724()) func_02020b84();
        break;
    }
}

BOOL func_02020c94(void) {
    WH_ASSERT(sSysState == WH_SYSSTATE_IDLE);
    func_0201f138(WH_SYSSTATE_BUSY);
    if (func_0209efe8(func_02020404) == WM_ERRCODE_OPERATING) return TRUE;
    func_0201f138(WH_SYSSTATE_ERROR);
    return FALSE;
}

void func_02020ce0(Callback *arg) {
    if (arg->errcode != WM_ERRCODE_SUCCESS) {
        func_0201f19c(arg->errcode);
        func_0201f138(WH_SYSSTATE_ERROR);
    }
}

/* Sets the information that the parent sends out with its beacon. */
void func_02020d00(const void *info, BOOL open) {
    func_020944a4(info, data_02193340, 0x30);
    data_02191fe0.userGameInfo = data_02193340;
    data_02191fe0.userGameInfoLength = 0x30;
    if (sSysState != WH_SYSSTATE_CONNECTED) return;
    func_020a078c(func_02020ce0, data_02193340, 0x30, data_02191fe0.ggid, data_02191fe0.tgid, open != 0 ? 1 : 0);
}
