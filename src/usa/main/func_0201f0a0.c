/* The wireless helper ("WH", after the names in its own messages): scanning,
 * connecting as parent or child, and sharing data or keys.
 *
 * One original file. Its variables are reached through the first of them,
 * data_02191e60, which only happens when the file defines them, and the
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

extern char *data_020c62b0[];
extern char *data_020c62dc[];
extern char *data_020c6338[];
extern char data_020c63a4[], data_020c63a8[], data_020c63b0[], data_020c63b4[], data_020c63e4[],
    data_020c6414[], data_020c6450[], data_020c6470[], data_020c6498[], data_020c64b8[], data_020c64d4[],
    data_020c64ec[], data_020c6504[], data_020c653c[], data_020c6554[], data_020c656c[], data_020c6580[],
    data_020c6590[], data_020c65b8[], data_020c65e8[], data_020c6614[], data_020c6628[], data_020c6648[],
    data_020c6664[], data_020c667c[], data_020c66a4[], data_020c66d8[], data_020c66fc[], data_020c6718[],
    data_020c6730[], data_020c674c[], data_020c6760[], data_020c677c[];

extern int OS_DisableIrq(void);
extern void OS_RestoreIrq(int state);
extern void func_020927e4(void *start, u32 size);
extern void func_0209281c(void *start, u32 size);
extern void DC_WaitWriteBufferEmpty(void);
extern void func_02093a20(u8 *mac);
extern void func_02093b08(void);
extern void func_020943b0(const void *src, void *dst, u32 size);
extern void func_02094688(const void *src, void *dst, u32 size);
extern u16 func_0209e214(void);
extern u16 func_0209e2b8(void);
extern int func_0209e404(void);
extern int func_0209e6fc(int port, void (*callback)(PortCallback *), void *arg);
extern int func_0209e7dc(void (*callback)(Callback *));
extern int func_0209e828(void (*callback)(Callback *), int aid);
extern int func_0209e930(void (*callback)(ChildCallback *), void *parent, void *ssid, BOOL powerSave, u16 authentication);
extern int func_0209ea0c(void (*callback)(Callback *));
extern int func_0209ebd4(void (*callback)(ScanCallback *), ScanParam *param);
extern int func_0209ecd4(void (*callback)(Callback *));
extern int func_0209ed1c(void (*callback)(ParentCallback *));
extern int func_0209edec(void (*callback)(Callback *), ParentParam *param);
extern int func_0209eef4(void (*callback)(Callback *));
extern int func_0209ef3c(void (*callback)(Callback *));
extern int func_0209ef7c(void *buffer, void (*callback)(Callback *), int dma);
extern int func_0209f128(void (*callback)(Callback *));
extern int func_0209f1b4(void (*callback)(SendCallback *), void *arg, const void *data, int size, int aids, int port, int priority);
extern int func_0209f310(void (*callback)(MPCallback *), void *recvBuffer, u16 recvSize, void *sendBuffer, u16 sendSize, u16 frequency);
extern int func_020a0288(SharingInfo *info, u32 port, u32 aids, int size, BOOL doubled);
extern int func_020a0504(SharingInfo *info);
extern int func_020a0510(SharingInfo *info, u32 port);
extern int func_020a053c(void (*callback)(MeasureCallback *), int csMode, int threshold, int channel, int time);
extern int func_020a0698(void (*callback)(Callback *), void *info, int length, u32 ggid, u16 tgid, u8 attribute);
extern int func_020a0800(void (*callback)(Callback *), int mode, void *key);
extern int func_020a6830(void *bss);

static u16 sMeasuredChannel = 0;
static u16 sChannelBusyRatio = 0;
u16 data_02191e60 = 0;             /* connect to the first parent found */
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

u16 data_02191ec0[10] ATTRIBUTE_ALIGN(32) = { 0 };              /* the key of a connection */
ScanParam data_02191ee0 ATTRIBUTE_ALIGN(32) = { 0 };
ParentParam data_02191f00 ATTRIBUTE_ALIGN(32) = { 0 };
ParentInfo data_02191f40 ATTRIBUTE_ALIGN(32) = { 0 };                /* the parent found */
SharingInfo data_02192200 ATTRIBUTE_ALIGN(32) = { 0 };               /* key sharing */
SharingInfo data_02192a20 ATTRIBUTE_ALIGN(32) = { 0 };               /* data sharing */
u8 data_02193240[0x20] ATTRIBUTE_ALIGN(32) = { 0 };             /* to send */
u8 data_02193260[0x40] ATTRIBUTE_ALIGN(32) = { 0 };             /* the user's game information */
u8 data_021932a0[0xc0] ATTRIBUTE_ALIGN(32) = { 0 };             /* received */
u8 data_02193360[0xf00] ATTRIBUTE_ALIGN(32) = { 0 };            /* the library's work area */

static inline BOOL IsValidGameInfo(ScanCallback *arg) {
    BOOL valid = FALSE;
    if (arg->gameInfoLength >= 16) valid = arg->gameInfoMagic == 1;
    return valid;
}

#define WH_ASSERT(exp) ((void)((exp) || (func_02093b08(), 0)))
#define WH_TRACE(args) if (sTraceFunc) sTraceFunc args

void func_0201f1a4(Callback *arg);
void func_0201f268(Callback *arg);
BOOL func_0201f208(void);
BOOL func_0201f2a0(void);
void func_0201f2f8(ParentCallback *arg);
BOOL func_0201f480(void);
void func_0201f514(MPCallback *arg);
BOOL func_0201f638(void);
BOOL func_0201f6d0(void);
void func_0201f700(Callback *arg);
BOOL func_0201f750(void);
void func_0201f778(Callback *arg);
BOOL func_0201f820(void);
void func_0201f900(ScanCallback *arg);
BOOL func_0201fb64(void);
void func_0201fb8c(Callback *arg);
BOOL func_0201fc18(void);
void func_0201fc78(Callback *arg);
BOOL func_0201fcd0(void);
void func_0201fd70(ChildCallback *arg);
BOOL func_0201fed8(void);
void func_0201ff44(MPCallback *arg);
BOOL func_02020084(void);
BOOL func_02020134(void);
void func_02020164(Callback *arg);
BOOL func_02020198(void);
void func_020201d0(Callback *arg);
BOOL func_020201f4(void);
void func_02020224(Callback *arg);
void func_02020304(SendCallback *arg);
void func_02020344(PortCallback *arg);
void func_020203b0(Callback *arg);
int func_020204fc(int channel);
void func_02020598(MeasureCallback *arg);
int func_02020664(void (*callback)(MeasureCallback *), int channel);
short func_020206e4(u16 bitmap);
void func_0202080c(Callback *arg);
BOOL func_0202082c(void);
void func_02020870(Callback *arg);
void func_02020b30(void);
void func_02020b4c(void);
void func_02020c8c(Callback *arg);

char *func_0201f0a0(int code) {
    if (code >= 0 && (u32)code < WH_ERRCODE_MAX) return data_020c62dc[code];
    return data_020c63a4;
}

char *func_0201f0c8(u32 state) {
    if (state < WM_STATECODE_MAX) return data_020c6338[state];
    return data_020c63a4;
}

/* Changes the state. */
void func_0201f0e4(int state) {
    WH_TRACE((data_020c63a8, data_020c62b0[sSysState]));
    sSysState = state;
    WH_TRACE((data_020c63b0, data_020c62b0[state]));
}

/* Keeps the first error. */
void func_0201f148(int code) {
    if (sSysState == WH_SYSSTATE_ERROR || sSysState == WH_SYSSTATE_FATAL) return;
    sErrCode = code;
}

/* Sets the parameters of the parent. */
BOOL func_0201f164(void) {
    int result;
    func_0201f0e4(WH_SYSSTATE_BUSY);
    result = func_0209edec(func_0201f1a4, &data_02191f00);
    if (result == WM_ERRCODE_OPERATING) return TRUE;
    func_0201f148(result);
    func_0201f0e4(WH_SYSSTATE_ERROR);
    return FALSE;
}

void func_0201f1a4(Callback *arg) {
    if (arg->errcode != WM_ERRCODE_SUCCESS) {
        func_0201f148(arg->errcode);
        func_0201f0e4(WH_SYSSTATE_ERROR);
        return;
    }
    if (sParentKeyFunc != 0) {
        if (!func_0201f208()) func_0201f0e4(WH_SYSSTATE_ERROR);
    } else {
        if (!func_0201f2a0()) func_0201f0e4(WH_SYSSTATE_ERROR);
    }
}

/* Sets the key of the parent. */
BOOL func_0201f208(void) {
    int result;
    u16 mode;
    func_0201f0e4(WH_SYSSTATE_BUSY);
    mode = sParentKeyFunc(data_02191ec0, &data_02191f00);
    result = func_020a0800(func_0201f268, mode, data_02191ec0);
    if (result == WM_ERRCODE_OPERATING) return TRUE;
    func_0201f148(result);
    func_0201f0e4(WH_SYSSTATE_ERROR);
    return FALSE;
}

void func_0201f268(Callback *arg) {
    if (arg->errcode != WM_ERRCODE_SUCCESS) {
        func_0201f148(arg->errcode);
        func_0201f0e4(WH_SYSSTATE_ERROR);
        return;
    }
    if (!func_0201f2a0()) func_0201f0e4(WH_SYSSTATE_ERROR);
}

/* Starts the parent. */
BOOL func_0201f2a0(void) {
    int result;
    if (sSysState == WH_SYSSTATE_CONNECTED || sSysState == WH_SYSSTATE_KEYSHARING || sSysState == WH_SYSSTATE_DATASHARING)
        return TRUE;
    result = func_0209ed1c(func_0201f2f8);
    if (result != WM_ERRCODE_OPERATING) {
        func_0201f148(result);
        return FALSE;
    }
    sMyAid = 0;
    sConnectBitmap = 1;
    return TRUE;
}

void func_0201f2f8(ParentCallback *arg) {
    u16 bit = 1 << arg->aid;
    int result;
    if (arg->errcode != WM_ERRCODE_SUCCESS) {
        func_0201f148(arg->errcode);
        func_0201f0e4(WH_SYSSTATE_ERROR);
        return;
    }
    switch (arg->state) {
    case WM_STATECODE_CONNECTED:
        WH_TRACE((data_020c63b4, arg->aid));
        if (sJudgeAcceptFunc != 0 && !sJudgeAcceptFunc(arg)) {
            result = func_0209e828(0, arg->aid);
            if (result == WM_ERRCODE_OPERATING) return;
            func_0201f148(result);
            func_0201f0e4(WH_SYSSTATE_ERROR);
            return;
        }
        sConnectBitmap |= bit;
        return;
    case WM_STATECODE_DISCONNECTED:
        WH_TRACE((data_020c63e4, arg->aid));
        sConnectBitmap &= ~bit;
        return;
    case WM_STATECODE_DISCONNECTED_FROM_MYSELF:
        WH_TRACE((data_020c6414, arg->aid));
        return;
    case WM_STATECODE_PARENT_START:
        if (!func_0201f480()) func_0201f0e4(WH_SYSSTATE_ERROR);
        return;
    case WM_STATECODE_BEACON_SENT:
        return;
    default:
        WH_TRACE((data_020c6450, arg->state));
        return;
    }
}

/* Starts the parent's exchange of packets. */
BOOL func_0201f480(void) {
    int result;
    if (sSysState == WH_SYSSTATE_CONNECTED || sSysState == WH_SYSSTATE_KEYSHARING || sSysState == WH_SYSSTATE_DATASHARING)
        return TRUE;
    func_0201f0e4(WH_SYSSTATE_CONNECTED);
    result = func_0209f310(func_0201f514, data_021932a0, sRecvBufferSize, data_02193240, sSendBufferSize, 1);
    if (result == WM_ERRCODE_OPERATING) return TRUE;
    func_0201f148(result);
    return FALSE;
}

void func_0201f514(MPCallback *arg) {
    int result;
    if (arg->errcode != WM_ERRCODE_SUCCESS) {
        func_0201f148(arg->errcode);
        func_0201f0e4(WH_SYSSTATE_ERROR);
        return;
    }
    switch (arg->state) {
    case WM_STATECODE_MP_START:
        if (sConnectMode == WH_CONNECTMODE_KS_PARENT) {
            if (sSysState == WH_SYSSTATE_CONNECTED) {
                if (func_0201f638()) return;
                WH_TRACE((data_020c6470));
                func_0201f0e4(WH_SYSSTATE_ERROR);
                return;
            } else if (sSysState == WH_SYSSTATE_KEYSHARING) {
                return;
            } else {
                /* not connected yet: that comes first (without this empty branch the code differs) */
            }
        } else if (sConnectMode == WH_CONNECTMODE_DS_PARENT) {
            u16 aids = 3;      /* the parent and one child */
            result = func_020a0288(&data_02192a20, WH_SHARE_PORT, aids, 16, TRUE);
            if (result != WM_ERRCODE_SUCCESS) {
                func_0201f148(result);
                func_0201f0e4(WH_SYSSTATE_ERROR);
                return;
            }
            func_0201f0e4(WH_SYSSTATE_DATASHARING);
            return;
        }
        func_0201f0e4(WH_SYSSTATE_CONNECTED);
        return;
    case WM_STATECODE_MP_IND:
    case WM_STATECODE_MPACK_IND:
    default:
        WH_TRACE((data_020c6450, arg->state));
        break;
    case WM_STATECODE_MPEND_IND:
        break;
    }
}

/* Starts the parent's key sharing. */
BOOL func_0201f638(void) {
    int result;
    func_0201f0e4(WH_SYSSTATE_KEYSHARING);
    result = func_020a0510(&data_02192200, WH_SHARE_PORT);
    if (result == WM_ERRCODE_SUCCESS) return TRUE;
    func_0201f148(result);
    return FALSE;
}

/* Ends the parent's key sharing. */
BOOL func_0201f66c(void) {
    int result = func_020a0504(&data_02192200);
    if (result != WM_ERRCODE_SUCCESS) {
        func_0201f148(result);
        return FALSE;
    }
    if (!func_0201f6d0()) {
        WH_TRACE((data_020c6498));
        func_02020b30();
        return FALSE;
    }
    return TRUE;
}

/* Ends the parent's exchange of packets. */
BOOL func_0201f6d0(void) {
    int result;
    func_0201f0e4(WH_SYSSTATE_BUSY);
    result = func_0209f128(func_0201f700);
    if (result == WM_ERRCODE_OPERATING) return TRUE;
    func_0201f148(result);
    return FALSE;
}

void func_0201f700(Callback *arg) {
    if (arg->errcode != WM_ERRCODE_SUCCESS) {
        func_0201f148(arg->errcode);
        func_02020b30();
        return;
    }
    if (func_0201f750()) return;
    WH_TRACE((data_020c64b8));
    func_02020b30();
}

/* Ends the parent. */
BOOL func_0201f750(void) {
    int result = func_0209ecd4(func_0201f778);
    if (result == WM_ERRCODE_OPERATING) return TRUE;
    func_0201f148(result);
    return FALSE;
}

void func_0201f778(Callback *arg) {
    if (arg->errcode != WM_ERRCODE_SUCCESS) {
        func_0201f148(arg->errcode);
        return;
    }
    func_0201f0e4(WH_SYSSTATE_IDLE);
}

/* Looks for parents, on one channel or on all of them. */
BOOL func_0201f79c(void (*callback)(void *bss), const u16 *mac, u16 channel) {
    WH_ASSERT(sSysState == WH_SYSSTATE_IDLE);
    func_0201f0e4(WH_SYSSTATE_SCANNING);
    sScanFunc = callback;
    sChannel = channel;
    data_02191ee0.channel = 0;
    data_02191e60 = FALSE;
    data_02191ee0.bssid[2] = mac[2];
    data_02191ee0.bssid[1] = mac[1];
    data_02191ee0.bssid[0] = mac[0];
    if (!func_0201f820()) {
        func_0201f0e4(WH_SYSSTATE_ERROR);
        return FALSE;
    }
    return TRUE;
}

/* Scans the next channel allowed. */
BOOL func_0201f820(void) {
    int result;
    int channels;
    WH_ASSERT(sSysState == WH_SYSSTATE_SCANNING);
    channels = func_0209e404();
    if (channels == WM_RADIO_DISABLED) {
        func_0201f148(WM_ERRCODE_ILLEGAL_STATE);
        return FALSE;
    }
    if (channels == 0) {
        func_0201f148(WH_ERRCODE_NO_RADIO);
        return FALSE;
    }
    if (sChannel == 0) {
        while (TRUE) {
            data_02191ee0.channel++;
            if (data_02191ee0.channel > 16) data_02191ee0.channel = 1;
            if (channels & (1 << (data_02191ee0.channel - 1))) break;
        }
    } else {
        data_02191ee0.channel = sChannel;
    }
    data_02191ee0.maxChannelTime = func_0209e214();
    data_02191ee0.scanBuf = &data_02191f40;
    result = func_0209ebd4(func_0201f900, &data_02191ee0);
    if (result != WM_ERRCODE_OPERATING) {
        func_0201f148(result);
        return FALSE;
    }
    return TRUE;
}

void func_0201f900(ScanCallback *arg) {
    if (arg->errcode != WM_ERRCODE_SUCCESS) {
        func_0201f148(arg->errcode);
        func_0201f0e4(WH_SYSSTATE_ERROR);
        return;
    }
    if (sSysState != WH_SYSSTATE_SCANNING) {
        if (!func_0201fb64()) func_0201f0e4(WH_SYSSTATE_ERROR);
        return;
    }
    switch (arg->state) {
    case WM_STATECODE_SCAN_START:
        return;
    case WM_STATECODE_PARENT_NOT_FOUND:
        break;
    case WM_STATECODE_PARENT_FOUND:
        WH_TRACE((data_020c6504, arg->mac[0], arg->mac[1], arg->mac[2], arg->mac[3], arg->mac[4], arg->mac[5]));
        func_020927e4(&data_02191f40, 0xc0);
        if (sPictochatFlag && func_020a6830(&data_02191f40)) {
            WH_TRACE((data_020c653c));
            if (sScanFunc) sScanFunc(&data_02191f40);
            break;
        }
        if (!IsValidGameInfo(arg)
            || (arg->ggid != data_02191f00.ggid && arg->ggid != WH_GAME_ID)) {
            WH_TRACE((data_020c6554));
            break;
        }
        if ((arg->attribute & 3) != 1) {
            WH_TRACE((data_020c656c));
            break;
        }
        WH_TRACE((data_020c6580));
        if (sScanFunc) sScanFunc(&data_02191f40);
        if (data_02191e60) {
            if (!func_0201fb64()) func_0201f0e4(WH_SYSSTATE_ERROR);
            return;
        }
        break;
    }
    if (!func_0201f820()) func_0201f0e4(WH_SYSSTATE_ERROR);
}

BOOL func_0201fb38(void) {
    if (sSysState != WH_SYSSTATE_SCANNING) return FALSE;
    func_0201f0e4(WH_SYSSTATE_BUSY);
    return TRUE;
}

/* Ends the scan. */
BOOL func_0201fb64(void) {
    int result = func_0209ea0c(func_0201fb8c);
    if (result == WM_ERRCODE_OPERATING) return TRUE;
    func_0201f148(result);
    return FALSE;
}

void func_0201fb8c(Callback *arg) {
    if (arg->errcode != WM_ERRCODE_SUCCESS) {
        func_0201f148(arg->errcode);
        return;
    }
    func_0201f0e4(WH_SYSSTATE_IDLE);
    if (!data_02191e60) return;
    if (sChildKeyFunc != 0) {
        if (!func_0201fc18()) func_0201f0e4(WH_SYSSTATE_ERROR);
    } else if (!func_0201fcd0()) {
        WH_TRACE((data_020c6590));
        func_0201f0e4(WH_SYSSTATE_ERROR);
    }
}

/* Sets the key of the child. */
BOOL func_0201fc18(void) {
    int result;
    u16 mode;
    func_0201f0e4(WH_SYSSTATE_BUSY);
    mode = sChildKeyFunc(data_02191ec0, &data_02191f40);
    result = func_020a0800(func_0201fc78, mode, data_02191ec0);
    if (result == WM_ERRCODE_OPERATING) return TRUE;
    func_0201f148(result);
    func_0201f0e4(WH_SYSSTATE_ERROR);
    return FALSE;
}

void func_0201fc78(Callback *arg) {
    if (arg->errcode != WM_ERRCODE_SUCCESS) {
        func_0201f148(arg->errcode);
        func_0201f0e4(WH_SYSSTATE_ERROR);
        return;
    }
    if (func_0201fcd0()) return;
    WH_TRACE((data_020c65b8));
    func_0201f0e4(WH_SYSSTATE_ERROR);
}

/* Connects to the parent found. */
BOOL func_0201fcd0(void) {
    int result;
    if (sSysState == WH_SYSSTATE_CONNECTED || sSysState == WH_SYSSTATE_KEYSHARING || sSysState == WH_SYSSTATE_DATASHARING) {
        WH_TRACE((data_020c65e8));
        return TRUE;
    }
    func_0201f0e4(WH_SYSSTATE_BUSY);
    result = func_0209e930(func_0201fd70, &data_02191f40, 0, TRUE, sChildKeyFunc != 0 ? 1 : 0);
    if (result == WM_ERRCODE_OPERATING) return TRUE;
    func_0201f148(result);
    return FALSE;
}

void func_0201fd70(ChildCallback *arg) {
    if (arg->errcode != WM_ERRCODE_SUCCESS) {
        func_0201f148(arg->errcode);
        if (arg->errcode == WM_ERRCODE_OVER_MAX_ENTRY) {
            func_0201f0e4(WH_SYSSTATE_ERROR);
        } else if (arg->errcode == WM_ERRCODE_NO_ENTRY) {
            func_0201f0e4(WH_SYSSTATE_ERROR);
        } else if (arg->errcode == WM_ERRCODE_FAILED) {
            func_0201f0e4(WH_SYSSTATE_CONNECT_FAIL);
        } else {
            func_0201f0e4(WH_SYSSTATE_ERROR);
        }
        return;
    }
    if (arg->state == WM_STATECODE_BEACON_LOST) return;
    if (arg->state == WM_STATECODE_CONNECTED) {
        WH_TRACE((data_020c6614));
        func_0201f0e4(WH_SYSSTATE_CONNECTED);
        if (!func_0201fed8()) {
            WH_TRACE((data_020c6628));
            func_0201f0e4(WH_SYSSTATE_BUSY);
        } else {
            sMyAid = arg->aid;
        }
        return;
    }
    if (arg->state == WM_STATECODE_CONNECT_START) return;
    if (arg->state == WM_STATECODE_DISCONNECTED) {
        WH_TRACE((data_020c6648));
        func_0201f148(WH_ERRCODE_DISCONNECTED);
        func_0201f0e4(WH_SYSSTATE_ERROR);
        return;
    }
    if (arg->state == WM_STATECODE_DISCONNECTED_FROM_MYSELF) return;
    WH_TRACE((data_020c6664, arg->state, func_0201f0c8(arg->state)));
    func_0201f0e4(WH_SYSSTATE_ERROR);
}

/* Starts the child's exchange of packets. */
BOOL func_0201fed8(void) {
    int result = func_0209f310(func_0201ff44, data_021932a0, sRecvBufferSize, data_02193240, sSendBufferSize, 1);
    if (result == WM_ERRCODE_OPERATING) return TRUE;
    func_0201f148(result);
    return FALSE;
}

void func_0201ff44(MPCallback *arg) {
    int result;
    if (arg->errcode != WM_ERRCODE_SUCCESS) {
        if (arg->errcode == WM_ERRCODE_SEND_FAILED || arg->errcode == 9 || arg->errcode == 13) return;
        func_0201f148(arg->errcode);
        func_02020b30();
        return;
    }
    switch (arg->state) {
    case WM_STATECODE_MP_START:
        if (sConnectMode == WH_CONNECTMODE_KS_CHILD) {
            if (sSysState == WH_SYSSTATE_KEYSHARING) return;
            if (sSysState == WH_SYSSTATE_CONNECTED) {
                if (func_02020084()) return;
                WH_TRACE((data_020c667c));
                func_02020b4c();
                return;
            }
        } else if (sConnectMode == WH_CONNECTMODE_DS_CHILD) {
            u16 aids = 3;      /* the parent and one child */
            result = func_020a0288(&data_02192a20, WH_SHARE_PORT, aids, 16, TRUE);
            if (result != WM_ERRCODE_SUCCESS) {
                func_0201f148(result);
                func_02020b4c();
                return;
            }
            WH_TRACE((data_020c66a4));
            func_0201f0e4(WH_SYSSTATE_DATASHARING);
            return;
        }
        func_0201f0e4(WH_SYSSTATE_CONNECTED);
        return;
    case WM_STATECODE_MPEND_IND:
    default:
        WH_TRACE((data_020c6450, arg->state));
        return;
    case WM_STATECODE_MP_IND:
    case WM_STATECODE_MPACK_IND:
        return;
    }
}

/* Starts the child's key sharing. */
BOOL func_02020084(void) {
    int result;
    if (sSysState == WH_SYSSTATE_KEYSHARING) return TRUE;
    if (sSysState != WH_SYSSTATE_CONNECTED) return FALSE;
    func_0201f0e4(WH_SYSSTATE_KEYSHARING);
    result = func_020a0510(&data_02192200, WH_SHARE_PORT);
    if (result == WM_ERRCODE_SUCCESS) return TRUE;
    func_0201f148(result);
    return FALSE;
}

/* Ends the child's key sharing. */
BOOL func_020200dc(void) {
    int result;
    if (sSysState != WH_SYSSTATE_KEYSHARING) return FALSE;
    func_0201f0e4(WH_SYSSTATE_BUSY);
    result = func_020a0504(&data_02192200);
    if (result != WM_ERRCODE_SUCCESS) {
        func_0201f148(result);
        return FALSE;
    }
    if (!func_02020134()) return FALSE;
    return TRUE;
}

/* Ends the child's exchange of packets. */
BOOL func_02020134(void) {
    int result;
    func_0201f0e4(WH_SYSSTATE_BUSY);
    result = func_0209f128(func_02020164);
    if (result == WM_ERRCODE_OPERATING) return TRUE;
    func_0201f148(result);
    return FALSE;
}

void func_02020164(Callback *arg) {
    if (arg->errcode != WM_ERRCODE_SUCCESS) {
        func_0201f148(arg->errcode);
        func_02020b4c();
        return;
    }
    if (func_02020198()) return;
    func_0201f0e4(WH_SYSSTATE_ERROR);
}

/* Leaves the parent. */
BOOL func_02020198(void) {
    int result;
    func_0201f0e4(WH_SYSSTATE_BUSY);
    result = func_0209e828(func_020201d0, 0);
    if (result == WM_ERRCODE_OPERATING) return TRUE;
    func_0201f148(result);
    func_02020b30();
    return FALSE;
}

void func_020201d0(Callback *arg) {
    if (arg->errcode != WM_ERRCODE_SUCCESS) {
        func_0201f148(arg->errcode);
        return;
    }
    func_0201f0e4(WH_SYSSTATE_IDLE);
}

BOOL func_020201f4(void) {
    int result;
    func_0201f0e4(WH_SYSSTATE_BUSY);
    result = func_0209ef3c(func_02020224);
    if (result == WM_ERRCODE_OPERATING) return TRUE;
    func_0201f148(result);
    return FALSE;
}

void func_02020224(Callback *arg) {
    if (arg->errcode != WM_ERRCODE_SUCCESS) {
        func_0201f0e4(WH_SYSSTATE_ERROR);
        func_0201f148(arg->errcode);
        return;
    }
    func_0201f0e4(WH_SYSSTATE_IDLE);
}

/* Sends data, then tells the caller whether that worked. */
BOOL func_02020258(const void *data, int size, void (*done)(BOOL ok)) {
    int result;
    func_0209281c(data_02193240, sSendBufferSize);
    result = func_0209f1b4(func_02020304, done, data, size, 0xffff, WH_DATA_PORT, 2);
    if (result != WM_ERRCODE_OPERATING) {
        WH_TRACE((data_020c66d8, func_0201f0a0(result)));
        return FALSE;
    }
    return TRUE;
}

void func_02020304(SendCallback *arg) {
    if (arg->errcode != WM_ERRCODE_SUCCESS && arg->errcode != WM_ERRCODE_SEND_FAILED) {
        func_0201f148(arg->errcode);
        return;
    }
    if (arg->done != 0) arg->done(arg->errcode == WM_ERRCODE_SUCCESS ? TRUE : FALSE);
}

void func_02020344(PortCallback *arg) {
    if (arg->errcode != WM_ERRCODE_SUCCESS) {
        func_0201f148(arg->errcode);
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

void func_020203b0(Callback *arg) {
    if (arg->errcode != WM_ERRCODE_SUCCESS) {
        func_0201f0e4(WH_SYSSTATE_FATAL);
        return;
    }
    func_0201f0e4(WH_SYSSTATE_STOP);
}

void func_020203d8(u32 ggid) {
    data_02191f00.ggid = ggid;
}

void func_020203e8(TraceFunc callback) {
    int irq = OS_DisableIrq();
    sTraceFunc = callback;
    OS_RestoreIrq(irq);
}

u16 func_02020408(void) {
    return sConnectBitmap;
}

int func_02020418(void) {
    return sSysState;
}

int func_02020428(void) {
    return sConnectMode;
}

void func_02020438(void *bss) {
}

/* Measures how busy the channels are. */
BOOL func_0202043c(void) {
    u16 mac[3];
    int result;
    u32 seed;
    func_02093a20((u8 *)mac);
    seed = *(u32 *)0x027ffc3c;     /* frames since the start */
    seed = mac[0] + seed + mac[1] + mac[2];
    sRand = seed * 69069 + 12345;
    sMeasuredChannel = 0;
    sChannelBusyRatio = 101;
    func_0201f0e4(WH_SYSSTATE_BUSY);
    result = func_020204fc(1);
    if (result == WH_CHANNEL_ALL_BUSY) {
        func_0201f148(WH_CHANNEL_ALL_BUSY);
        func_0201f0e4(WH_SYSSTATE_ERROR);
        return FALSE;
    }
    if (result == WM_ERRCODE_OPERATING) return TRUE;
    func_0201f148(result);
    func_0201f0e4(WH_SYSSTATE_ERROR);
    return FALSE;
}

/* Measures the next channel allowed, from the one given. */
int func_020204fc(int channel) {
    int channels = func_0209e404();
    if (channels == WM_RADIO_DISABLED) {
        func_0201f148(WM_ERRCODE_ILLEGAL_STATE);
        func_0201f0e4(WH_SYSSTATE_ERROR);
        return WM_ERRCODE_ILLEGAL_STATE;
    }
    if (channels == 0) {
        func_0201f148(WH_ERRCODE_NO_RADIO);
        func_0201f0e4(WH_SYSSTATE_ERROR);
        return WH_CHANNEL_ALL_BUSY;
    }
    while (!(channels & (1 << (channel - 1)))) {
        channel = (u16)(channel + 1);
        if ((u32)channel > 16) return WH_CHANNEL_ALL_BUSY;
    }
    return (u16)func_02020664(func_02020598, channel);
}

void func_02020598(MeasureCallback *arg) {
    int result;
    u16 ratio, channel;
    if (arg->errcode != WM_ERRCODE_SUCCESS) {
        func_0201f148(arg->errcode);
        func_0201f0e4(WH_SYSSTATE_ERROR);
        return;
    }
    WH_TRACE((data_020c66fc, arg->channel, arg->ratio));
    ratio = arg->ratio;
    channel = arg->channel;
    if (sChannelBusyRatio > ratio) {
        sChannelBusyRatio = ratio;
        sChannelBitmap = 1 << (channel - 1);
    } else if (sChannelBusyRatio == ratio) {
        sChannelBitmap |= 1 << (channel - 1);
    }
    result = func_020204fc((u16)(channel + 1));
    if (result == WH_CHANNEL_ALL_BUSY) {
        func_0201f0e4(WH_SYSSTATE_MEASURECHANNEL);
        return;
    }
    if (result != WM_ERRCODE_OPERATING) func_0201f0e4(WH_SYSSTATE_ERROR);
}

int func_02020664(void (*callback)(MeasureCallback *), int channel) {
    return func_020a053c(callback, 3, 17, channel, 30);
}

/* The channel that was least busy. */
u16 func_02020684(void) {
    WH_ASSERT(sSysState == WH_SYSSTATE_MEASURECHANNEL);
    func_0201f0e4(WH_SYSSTATE_IDLE);
    sMeasuredChannel = func_020206e4(sChannelBitmap);
    WH_TRACE((data_020c6718, sMeasuredChannel));
    return sMeasuredChannel;
}

/* One of the channels in the bitmap, by chance. */
short func_020206e4(u16 bitmap) {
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

BOOL func_020207c0(void) {
    sRecvBufferSize = 0;
    sSendBufferSize = 0;
    sReceiveFunc = 0;
    sMyAid = 0;
    sConnectBitmap = 1;
    sErrCode = WM_ERRCODE_SUCCESS;
    data_02191f00.userGameInfo = 0;
    data_02191f00.userGameInfoLength = 0;
    sJudgeAcceptFunc = 0;
    if (!func_0202082c()) return FALSE;
    return TRUE;
}

void func_0202080c(Callback *arg) {
    if (arg->errcode == 8) {
        func_0201f0e4(WH_SYSSTATE_ERROR);
        func_02093b08();
    }
}

BOOL func_0202082c(void) {
    int result;
    func_0201f0e4(WH_SYSSTATE_BUSY);
    result = func_0209ef7c(data_02193360, func_02020870, 0);
    if (result == WM_ERRCODE_OPERATING) return TRUE;
    func_0201f148(result);
    func_0201f0e4(WH_SYSSTATE_FATAL);
    return FALSE;
}

void func_02020870(Callback *arg) {
    int result;
    if (arg->errcode != WM_ERRCODE_SUCCESS) {
        func_0201f148(arg->errcode);
        func_0201f0e4(WH_SYSSTATE_FATAL);
        return;
    }
    result = func_0209e7dc(func_0202080c);
    if (result != WM_ERRCODE_SUCCESS) {
        func_0201f148(result);
        func_0201f0e4(WH_SYSSTATE_FATAL);
        return;
    }
    func_0201f0e4(WH_SYSSTATE_IDLE);
}

/* Starts as parent. */
BOOL func_020208c0(int mode, u16 tgid, u16 channel) {
    WH_ASSERT(sSysState == WH_SYSSTATE_IDLE);
    sRecvBufferSize = 0x80;
    sSendBufferSize = 0x20;
    WH_TRACE((data_020c64d4, sRecvBufferSize));
    WH_TRACE((data_020c64ec, sSendBufferSize));
    sConnectMode = mode;
    func_0201f0e4(WH_SYSSTATE_BUSY);
    data_02191f00.tgid = tgid;
    data_02191f00.channel = channel;
    data_02191f00.beaconPeriod = func_0209e2b8();
    data_02191f00.parentMaxSize = 16;
    data_02191f00.childMaxSize = 16;
    data_02191f00.maxEntry = 1;
    data_02191f00.continuous = 0;
    data_02191f00.multiBootFlag = 0;
    data_02191f00.entryFlag = 1;
    data_02191f00.keySharing = mode == WH_CONNECTMODE_KS_PARENT ? 1 : 0;
    switch (mode) {
    case WH_CONNECTMODE_MP_PARENT:
    case WH_CONNECTMODE_KS_PARENT:
    case WH_CONNECTMODE_DS_PARENT:
        return func_0201f164();
    }
    WH_TRACE((data_020c6730, mode));
    return FALSE;
}

/* Starts as child of a parent found earlier. */
BOOL func_020209d0(int mode, const void *bss) {
    WH_ASSERT(sSysState == WH_SYSSTATE_IDLE);
    sRecvBufferSize = 0xc0;
    sSendBufferSize = 0x20;
    WH_TRACE((data_020c64d4, sRecvBufferSize));
    WH_TRACE((data_020c64ec, sSendBufferSize));
    sConnectMode = mode;
    func_0201f0e4(WH_SYSSTATE_BUSY);
    switch (mode) {
    case WH_CONNECTMODE_MP_CHILD:
    case WH_CONNECTMODE_KS_CHILD:
    case WH_CONNECTMODE_DS_CHILD:
        func_02094688(bss, &data_02191f40, 0xc0);
        func_0209281c(&data_02191f40, 0xc0);
        DC_WaitWriteBufferEmpty();
        if (sChildKeyFunc != 0) return func_0201fc18();
        return func_0201fcd0();
    }
    WH_TRACE((data_020c6730, mode));
    return FALSE;
}

void func_02020ad0(ReceiveFunc callback) {
    sReceiveFunc = callback;
    if (func_0209e6fc(WH_DATA_PORT, func_02020344, 0) != WM_ERRCODE_SUCCESS) {
        func_0201f0e4(WH_SYSSTATE_ERROR);
        WH_TRACE((data_020c674c));
    }
}

BOOL func_02020b24(const void *data, int size, void (*done)(BOOL ok)) {
    return func_02020258(data, size, done);
}

void func_02020b30(void) {
    if (!func_020201f4()) func_0201f0e4(WH_SYSSTATE_FATAL);
}

/* Ends whatever is going on. */
void func_02020b4c(void) {
    if (sSysState == WH_SYSSTATE_IDLE) {
        WH_TRACE((data_020c6760));
        return;
    }
    WH_TRACE((data_020c677c, sSysState));
    if (sSysState != WH_SYSSTATE_KEYSHARING && sSysState != WH_SYSSTATE_DATASHARING && sSysState != WH_SYSSTATE_CONNECTED) {
        func_0201f0e4(WH_SYSSTATE_BUSY);
        func_02020b30();
        return;
    }
    func_0201f0e4(WH_SYSSTATE_BUSY);
    switch (sConnectMode) {
    case WH_CONNECTMODE_KS_CHILD:
        if (!func_020200dc()) func_02020b30();
        break;
    case WH_CONNECTMODE_MP_CHILD:
    case WH_CONNECTMODE_DS_CHILD:
        if (!func_02020134()) func_02020b30();
        break;
    case WH_CONNECTMODE_KS_PARENT:
        if (!func_0201f66c()) func_02020b30();
        break;
    case WH_CONNECTMODE_MP_PARENT:
    case WH_CONNECTMODE_DS_PARENT:
        if (!func_0201f6d0()) func_02020b30();
        break;
    }
}

BOOL func_02020c40(void) {
    WH_ASSERT(sSysState == WH_SYSSTATE_IDLE);
    func_0201f0e4(WH_SYSSTATE_BUSY);
    if (func_0209eef4(func_020203b0) == WM_ERRCODE_OPERATING) return TRUE;
    func_0201f0e4(WH_SYSSTATE_ERROR);
    return FALSE;
}

void func_02020c8c(Callback *arg) {
    if (arg->errcode != WM_ERRCODE_SUCCESS) {
        func_0201f148(arg->errcode);
        func_0201f0e4(WH_SYSSTATE_ERROR);
    }
}

/* Sets the information that the parent sends out with its beacon. */
void func_02020cac(const void *info, BOOL open) {
    func_020943b0(info, data_02193260, 0x30);
    data_02191f00.userGameInfo = data_02193260;
    data_02191f00.userGameInfoLength = 0x30;
    if (sSysState != WH_SYSSTATE_CONNECTED) return;
    func_020a0698(func_02020c8c, data_02193260, 0x30, data_02191f00.ggid, data_02191f00.tgid, open != 0 ? 1 : 0);
}
