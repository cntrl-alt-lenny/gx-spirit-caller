#include "../game/wh_messages.h"
#include <nitro/mi.h>
#include <nitro/os_irq.h>
#include <nitro/wm_state.h>
#include "../game/wh_names.h"
#include "../game/data_strings.h"

/* The wireless helper ("WH", after the names in its own messages): scanning,
 * connecting as parent or child, and sharing data or keys.
 *
 * One original file. Its variables are reached through the first of them,
 * gWhConnectToFirst, which only happens when the file defines them, and the
 * buffers are 32-byte aligned, as the wireless library asks. That alignment
 * also decides how the assertions compile. */
/* The WH_ and WM_ names of states, results and events are the ones that the game prints. */
#include "game/wireless.h"
#include "../game/wm_records.h"
#include "game/wm_sharing.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int BOOL;

#define FALSE 0
#define TRUE 1
#define ALIGNED(n) __attribute__((aligned(n)))

/* The result codes, in the order of the table of their names. */
enum {
    WM_ERRCODE_SUCCESS,
    WM_ERRCODE_FAILED,
    WM_ERRCODE_OPERATING,
    WM_ERRCODE_ILLEGAL_STATE,
    WM_ERRCODE_FIFO_ERROR = 8,
    WM_ERRCODE_TIMEOUT,
    WM_ERRCODE_NO_ENTRY = 11,
    WM_ERRCODE_OVER_MAX_ENTRY,
    WM_ERRCODE_INVALID_POLLBITMAP,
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

typedef struct {
    WmScanParameter request;
    u8 tail[0x20 - sizeof(WmScanParameter)];
} ScanParam;

/* What the library writes about a parent that it found. It fills in 0xc0 bytes;
 * the next variable starts after 0x2c0. */
#include "game/wm_parent_info.h"

typedef void (*TraceFunc)(const char *format, ...);
typedef void (*ReceiveFunc)(u16 aid, void *data, u16 length);
typedef u16 (*KeyFunc)(void *key, void *parent);

extern void DC_InvalidateRange(void *start, u32 size);
extern void DC_FlushRange(void *start, u32 size);
extern void DC_WaitWriteBufferEmpty(void);
extern void OS_GetMacAddress(u8 *dst);
extern void OS_HaltForever(void);
extern void MI_CpuCopyBytes(const void *src, void *dst, u32 size);
extern u16 WM_GetDispersionBeaconPeriod(void);
extern int WM_SetPortCallback(int port, WmCallback callback, int arg);
extern int WM_SetIndCallback(WmCallback callback);
extern int WM_Disconnect(WmCallback callback, unsigned int aid);
extern int WM_StartConnectEx(WmCallback callback, unsigned short *parent, void *unk08,
                             unsigned int unk20, unsigned short unk26);
extern int WM_EndScan(WmCallback callback);
extern int WM_StartScan(WmCallback callback, struct WmScanParameter *msg);
extern int WM_EndParent(WmCallback callback);
extern int WM_StartParent(WmCallback callback);
extern int WM_SetParentParameter(WmCallback callback, struct WmParentParameter *c);
extern int WM_End(WmCallback callback);
extern int WM_Reset(WmCallback callback);
extern int WM_Initialize(void *memory, WmCallback callback, int dma);
extern int WM_EndMP(WmCallback callback);
extern int WM_SetMPDataToPortEx(WmCallback callback, void *arg, void *data, unsigned int size,
                                unsigned short aids, unsigned short port, unsigned short priority);
/* The two calls narrow the receive size before passing it. */
extern int WM_StartMP(WmCallback callback, void *receiveBuffer, int receiveSize, void *sendBuffer,
                      unsigned short sendSize, unsigned short frequency);
extern int WM_StartDataSharing(struct WmDataSharing *sharing, unsigned int port, unsigned int aids,
                               int stride, int isDouble);
extern int WM_EndKeySharing(struct WmDataSharing *p);
extern int WM_StartKeySharing(struct WmDataSharing *sharing, int port);
extern int WM_MeasureChannel(WmCallback callback, int how, int threshold, int channel,
                             unsigned short time);
extern int WM_SetGameInfo(WmCallback callback, void *data, unsigned int size, int d,
                          unsigned short e, unsigned char f);
extern int WM_SetWEPKey(WmCallback callback, int mode, void *key);
extern int Wm_IsPictochatBeacon(ParentInfo *beacon);

static u16 sBestChannel = 0;
static u16 sLowestLoad = 0;
u16 gWhConnectToFirst = 0; /* connect to the first parent found */
static u16 sPresentAids = 0;
static u16 sWantedChannel = 0;
static u16 sQuietChannels = 0;
static u16 sOwnAid = 0;
static KeyFunc sMakeParentKey = 0;
static int sSendBytes = 0;
static int sRole = 0;
static BOOL (*sAcceptChild)(WmParentEvent *) = 0;
static TraceFunc sLog = 0;
static int sFirstError = 0;
static int sState = WH_SYSSTATE_STOP;
static u32 sRandom = 0;
static void (*sOnParentFound)(void *parent) = 0;
static int sReceiveBytes = 0;
static BOOL sReportPictochat = 0;
static KeyFunc sMakeChildKey = 0;
static ReceiveFunc sOnReceive = 0;

u16 gWhWepKey[10] ALIGNED(32) = {0}; /* the key of a connection */
ScanParam gWhScanParam ALIGNED(32) = {0};
WmParentParameter gWhParentParameters ALIGNED(32) = {0};
WmParentBuffer gWhParentInfo ALIGNED(32) = {0};    /* the parent found */
WmDataSharing gWhKeySharingInfo ALIGNED(32) = {0}; /* key sharing */
WmDataSharing gWhDataSharing ALIGNED(32) = {0};    /* data sharing */
u8 gWhSendBuffer[0x20] ALIGNED(32) = {0};          /* to send */
u8 gWhGameInfo[0x40] ALIGNED(32) = {0};            /* the user's game information */
u8 gWhReceiveBuffer[0xc0] ALIGNED(32) = {0};       /* received */
u8 gWhWmWork[0xf00] ALIGNED(32) = {0};             /* the library's work area */

static inline BOOL hasGameInfo(WmScanEvent *arg) {
    BOOL valid = FALSE;
    if (arg->infoSize >= 16) {
        valid = arg->info.game.infoMark == 1;
    }
    return valid;
}

#define STOP_UNLESS(exp) ((void)((exp) || (OS_HaltForever(), 0)))
#define LOG(args) if (sLog) sLog args

void Wh_OnParentParametersSet(union WmEvent *event);
void Wh_OnParentKeySet(union WmEvent *event);
BOOL Wh_SetParentKey(void);
BOOL Wh_StartParent(void);
void Wh_OnParentEvent(union WmEvent *event);
BOOL Wh_StartParentPackets(void);
void Wh_OnParentPackets(union WmEvent *event);
BOOL WH_StateInStartParentKeyShare(void);
BOOL WH_StateInEndParentMP(void);
void Wh_OnParentPacketsEnded(union WmEvent *event);
BOOL WH_StateInEndParent(void);
void Wh_OnParentEnded(union WmEvent *event);
BOOL Wh_ScanNextChannel(void);
void WH_StateOutStartScan(union WmEvent *event);
BOOL Wh_EndScan(void);
void WH_StateOutEndScan(union WmEvent *event);
BOOL Wh_SetChildKey(void);
void WH_StateOutSetChildWEPKey(union WmEvent *event);
BOOL WH_StateInStartChild(void);
void Wh_OnChildEvent(union WmEvent *event);
BOOL WH_StateInStartChildMP(void);
void WH_StateOutStartChildMP(union WmEvent *event);
BOOL WH_StateInStartChildKeyShare(void);
BOOL Wh_EndChildPackets(void);
void Wh_OnChildPacketsEnded(union WmEvent *event);
BOOL Wh_LeaveParent(void);
void Wh_OnParentLeft(union WmEvent *arg);
BOOL Wh_StartReset(void);
void Wh_OnReset(union WmEvent *event);
void Wh_OnDataSent(union WmEvent *event);
void Wh_OnPortEvent(union WmEvent *event);
void Wh_OnEnded(union WmEvent *event);
int Wh_MeasureNextChannel(int channel);
void Wh_OnChannelMeasured(union WmEvent *event);
int Wh_StartMeasuring(WmCallback callback, int channel);
short Wh_PickRandomChannel(u16 bitmap);
void Wh_OnIndication(union WmEvent *event);
BOOL Wh_StartManager(void);
void Wh_OnManagerStarted(union WmEvent *event);
void Wh_Reset(void);
void WH_Finalize(void);
void Wh_OnGameInfoSet(union WmEvent *event);

char *Wh_GetErrorName(int code) {
    if (code >= 0 && (u32)code < ERROR_COUNT) {
        return gWhErrorNames[code];
    }
    return gWhUnknownName;
}

char *Wh_GetEventName(u32 state) {
    if (state < EVENT_COUNT) {
        return gWhEventNames[state];
    }
    return gWhUnknownName;
}

/* Changes the state. */
void Wh_SetState(int state) {
    LOG((gWhOldStateFormat, gWh_StateNames[sState]));
    sState = state;
    LOG((gWhNewStateFormat, gWh_StateNames[state]));
}

/* Keeps the first error. */
void Wh_SetError(int code) {
    if (sState == WH_SYSSTATE_ERROR || sState == WH_SYSSTATE_FATAL) {
        return;
    }
    sFirstError = code;
}

/* Sets the parameters of the parent. */
BOOL Wh_SetParentParameters(void) {
    int result;
    Wh_SetState(WH_SYSSTATE_BUSY);
    result = WM_SetParentParameter(Wh_OnParentParametersSet, &gWhParentParameters);
    if (result == WM_ERRCODE_OPERATING) {
        return TRUE;
    }
    Wh_SetError(result);
    Wh_SetState(WH_SYSSTATE_ERROR);
    return FALSE;
}

void Wh_OnParentParametersSet(union WmEvent *event) {
    WmEventHeader *arg = &event->head;

    if (arg->error != WM_ERRCODE_SUCCESS) {
        Wh_SetError(arg->error);
        Wh_SetState(WH_SYSSTATE_ERROR);
        return;
    }
    if (sMakeParentKey != 0) {
        if (!Wh_SetParentKey()) {
            Wh_SetState(WH_SYSSTATE_ERROR);
        }
    } else {
        if (!Wh_StartParent()) {
            Wh_SetState(WH_SYSSTATE_ERROR);
        }
    }
}

/* Sets the key of the parent. */
BOOL Wh_SetParentKey(void) {
    int result;
    u16 mode;
    Wh_SetState(WH_SYSSTATE_BUSY);
    mode = sMakeParentKey(gWhWepKey, &gWhParentParameters);
    result = WM_SetWEPKey(Wh_OnParentKeySet, mode, gWhWepKey);
    if (result == WM_ERRCODE_OPERATING) {
        return TRUE;
    }
    Wh_SetError(result);
    Wh_SetState(WH_SYSSTATE_ERROR);
    return FALSE;
}

void Wh_OnParentKeySet(union WmEvent *event) {
    WmEventHeader *arg = &event->head;

    if (arg->error != WM_ERRCODE_SUCCESS) {
        Wh_SetError(arg->error);
        Wh_SetState(WH_SYSSTATE_ERROR);
        return;
    }
    if (!Wh_StartParent()) {
        Wh_SetState(WH_SYSSTATE_ERROR);
    }
}

/* Starts the parent. */
BOOL Wh_StartParent(void) {
    int result;
    if (sState == WH_SYSSTATE_CONNECTED || sState == WH_SYSSTATE_KEYSHARING ||
        sState == WH_SYSSTATE_DATASHARING) {
        return TRUE;
    }
    result = WM_StartParent(Wh_OnParentEvent);
    if (result != WM_ERRCODE_OPERATING) {
        Wh_SetError(result);
        return FALSE;
    }
    sOwnAid = 0;
    sPresentAids = 1;
    return TRUE;
}

void Wh_OnParentEvent(union WmEvent *event) {
    WmParentEvent *arg = &event->parent;
    u16 bit = 1 << arg->aid;
    int result;
    if (arg->error != WM_ERRCODE_SUCCESS) {
        Wh_SetError(arg->error);
        Wh_SetState(WH_SYSSTATE_ERROR);
        return;
    }
    switch (arg->state) {
    case WM_STATECODE_CONNECTED:
        LOG((gWh_NewChildLogFormat, arg->aid));
        if (sAcceptChild != 0 && !sAcceptChild(arg)) {
            result = WM_Disconnect(0, arg->aid);
            if (result == WM_ERRCODE_OPERATING) {
                return;
            }
            Wh_SetError(result);
            Wh_SetState(WH_SYSSTATE_ERROR);
            return;
        }
        sPresentAids |= bit;
        return;
    case WM_STATECODE_DISCONNECTED:
        LOG((gWhChildDisconnectedLog, arg->aid));
        sPresentAids &= ~bit;
        return;
    case WM_STATECODE_DISCONNECTED_FROM_MYSELF:
        LOG((gWhChildDisconnectedBySelfLog, arg->aid));
        return;
    case WM_STATECODE_PARENT_START:
        if (!Wh_StartParentPackets()) {
            Wh_SetState(WH_SYSSTATE_ERROR);
        }
        return;
    case WM_STATECODE_BEACON_SENT:
        return;
    default:
        LOG((gWhUnknownIndicateLog, arg->state));
        return;
    }
}

/* Starts the parent's exchange of packets. */
BOOL Wh_StartParentPackets(void) {
    int result;
    if (sState == WH_SYSSTATE_CONNECTED || sState == WH_SYSSTATE_KEYSHARING ||
        sState == WH_SYSSTATE_DATASHARING) {
        return TRUE;
    }
    Wh_SetState(WH_SYSSTATE_CONNECTED);
    result = WM_StartMP(Wh_OnParentPackets, gWhReceiveBuffer, (u16)sReceiveBytes, gWhSendBuffer,
                        sSendBytes, 1);
    if (result == WM_ERRCODE_OPERATING) {
        return TRUE;
    }
    Wh_SetError(result);
    return FALSE;
}

void Wh_OnParentPackets(union WmEvent *event) {
    WmPacketEvent *arg = &event->packet;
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
                if (WH_StateInStartParentKeyShare()) {
                    return;
                }
                LOG((gWhParentKeyShareFailedText));
                Wh_SetState(WH_SYSSTATE_ERROR);
                return;
            } else if (sState == WH_SYSSTATE_KEYSHARING) {
                return;
            } else {
                /* Not connected yet: that comes first. Without this branch the code differs. */
            }
        } else if (sRole == ROLE_DATA_PARENT) {
            u16 aids = 3; /* the parent and one child */
            result = WM_StartDataSharing(&gWhDataSharing, SHARING_PORT, aids, 16, TRUE);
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
        LOG((gWhUnknownIndicateLog, arg->state));
        break;
    case WM_STATECODE_MPEND_IND:
        break;
    }
}

/* Starts the parent's key sharing. */
BOOL WH_StateInStartParentKeyShare(void) {
    int result;
    Wh_SetState(WH_SYSSTATE_KEYSHARING);
    result = WM_StartKeySharing(&gWhKeySharingInfo, SHARING_PORT);
    if (result == WM_ERRCODE_SUCCESS) {
        return TRUE;
    }
    Wh_SetError(result);
    return FALSE;
}

/* Ends the parent's key sharing. */
BOOL Wh_EndParentKeyShare(void) {
    int result = WM_EndKeySharing(&gWhKeySharingInfo);
    if (result != WM_ERRCODE_SUCCESS) {
        Wh_SetError(result);
        return FALSE;
    }
    if (!WH_StateInEndParentMP()) {
        LOG((gWhEndParentMpFailedLog));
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
    if (result == WM_ERRCODE_OPERATING) {
        return TRUE;
    }
    Wh_SetError(result);
    return FALSE;
}

void Wh_OnParentPacketsEnded(union WmEvent *event) {
    WmEventHeader *arg = &event->head;

    if (arg->error != WM_ERRCODE_SUCCESS) {
        Wh_SetError(arg->error);
        Wh_Reset();
        return;
    }
    if (WH_StateInEndParent()) {
        return;
    }
    LOG((gWhEndParentFailedLog));
    Wh_Reset();
}

/* Ends the parent. */
BOOL WH_StateInEndParent(void) {
    int result = WM_EndParent(Wh_OnParentEnded);
    if (result == WM_ERRCODE_OPERATING) {
        return TRUE;
    }
    Wh_SetError(result);
    return FALSE;
}

void Wh_OnParentEnded(union WmEvent *event) {
    WmEventHeader *arg = &event->head;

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
    gWhScanParam.request.channel = 0;
    gWhConnectToFirst = FALSE;
    gWhScanParam.request.macWords[2] = mac[2];
    gWhScanParam.request.macWords[1] = mac[1];
    gWhScanParam.request.macWords[0] = mac[0];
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
            gWhScanParam.request.channel++;
            if (gWhScanParam.request.channel > 16) {
                gWhScanParam.request.channel = 1;
            }
            if (channels & (1 << (gWhScanParam.request.channel - 1))) {
                break;
            }
        }
    } else {
        gWhScanParam.request.channel = sWantedChannel;
    }
    gWhScanParam.request.time = WM_GetDispersionScanPeriod();
    gWhScanParam.request.foundParent = &gWhParentInfo.parent;
    result = WM_StartScan(WH_StateOutStartScan, &gWhScanParam.request);
    if (result != WM_ERRCODE_OPERATING) {
        Wh_SetError(result);
        return FALSE;
    }
    return TRUE;
}

void WH_StateOutStartScan(union WmEvent *event) {
    WmScanEvent *arg = &event->scan;
    if (arg->error != WM_ERRCODE_SUCCESS) {
        Wh_SetError(arg->error);
        Wh_SetState(WH_SYSSTATE_ERROR);
        return;
    }
    if (sState != WH_SYSSTATE_SCANNING) {
        if (!Wh_EndScan()) {
            Wh_SetState(WH_SYSSTATE_ERROR);
        }
        return;
    }
    switch (arg->state) {
    case WM_STATECODE_SCAN_START:
        return;
    case WM_STATECODE_PARENT_NOT_FOUND:
        break;
    case WM_STATECODE_PARENT_FOUND:
        LOG((gWh_StartScanMacLogFormat, arg->mac[0], arg->mac[1], arg->mac[2], arg->mac[3],
             arg->mac[4], arg->mac[5]));
        DC_InvalidateRange(&gWhParentInfo.parent, 0xc0);
        if (sReportPictochat && Wm_IsPictochatBeacon(&gWhParentInfo.parent)) {
            LOG((gWhPictochatFoundMessage));
            if (sOnParentFound) {
                sOnParentFound(&gWhParentInfo.parent);
            }
            break;
        }
        if (!hasGameInfo(arg) || (arg->info.game.gameGroup != gWhParentParameters.gameGroup &&
                                  arg->info.game.gameGroup != OTHER_GAME_GROUP)) {
            LOG((gWhNotMyParentGgidText));
            break;
        }
        if ((arg->info.game.infoFlags & 3) != 1) {
            LOG((gWhNotReceivingEntryMessage));
            break;
        }
        LOG((gWhParentFoundLog));
        if (sOnParentFound) {
            sOnParentFound(&gWhParentInfo.parent);
        }
        if (gWhConnectToFirst) {
            if (!Wh_EndScan()) {
                Wh_SetState(WH_SYSSTATE_ERROR);
            }
            return;
        }
        break;
    }
    if (!Wh_ScanNextChannel()) {
        Wh_SetState(WH_SYSSTATE_ERROR);
    }
}

BOOL Wh_StopScan(void) {
    if (sState != WH_SYSSTATE_SCANNING) {
        return FALSE;
    }
    Wh_SetState(WH_SYSSTATE_BUSY);
    return TRUE;
}

/* Ends the scan. */
BOOL Wh_EndScan(void) {
    int result = WM_EndScan(WH_StateOutEndScan);
    if (result == WM_ERRCODE_OPERATING) {
        return TRUE;
    }
    Wh_SetError(result);
    return FALSE;
}

void WH_StateOutEndScan(union WmEvent *event) {
    WmEventHeader *arg = &event->head;

    if (arg->error != WM_ERRCODE_SUCCESS) {
        Wh_SetError(arg->error);
        return;
    }
    Wh_SetState(WH_SYSSTATE_IDLE);
    if (!gWhConnectToFirst) {
        return;
    }
    if (sMakeChildKey != 0) {
        if (!Wh_SetChildKey()) {
            Wh_SetState(WH_SYSSTATE_ERROR);
        }
    } else if (!WH_StateInStartChild()) {
        LOG((gWhEndScanStartChildFailedMessage));
        Wh_SetState(WH_SYSSTATE_ERROR);
    }
}

/* Sets the key of the child. */
BOOL Wh_SetChildKey(void) {
    int result;
    u16 mode;
    Wh_SetState(WH_SYSSTATE_BUSY);
    mode = sMakeChildKey(gWhWepKey, &gWhParentInfo.parent);
    result = WM_SetWEPKey(WH_StateOutSetChildWEPKey, mode, gWhWepKey);
    if (result == WM_ERRCODE_OPERATING) {
        return TRUE;
    }
    Wh_SetError(result);
    Wh_SetState(WH_SYSSTATE_ERROR);
    return FALSE;
}

void WH_StateOutSetChildWEPKey(union WmEvent *event) {
    WmEventHeader *arg = &event->head;

    if (arg->error != WM_ERRCODE_SUCCESS) {
        Wh_SetError(arg->error);
        Wh_SetState(WH_SYSSTATE_ERROR);
        return;
    }
    if (WH_StateInStartChild()) {
        return;
    }
    LOG((gWhWepKeyStartChildFailedLog));
    Wh_SetState(WH_SYSSTATE_ERROR);
}

/* Connects to the parent found. */
BOOL WH_StateInStartChild(void) {
    int result;
    if (sState == WH_SYSSTATE_CONNECTED || sState == WH_SYSSTATE_KEYSHARING ||
        sState == WH_SYSSTATE_DATASHARING) {
        LOG((gWhStartChildAlreadyConnectedLog));
        return TRUE;
    }
    Wh_SetState(WH_SYSSTATE_BUSY);
    result = WM_StartConnectEx(Wh_OnChildEvent, gWhParentInfo.words, 0, TRUE,
                               sMakeChildKey != 0 ? 1 : 0);
    if (result == WM_ERRCODE_OPERATING) {
        return TRUE;
    }
    Wh_SetError(result);
    return FALSE;
}

void Wh_OnChildEvent(union WmEvent *event) {
    WmConnectEvent *arg = &event->connect;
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
    if (arg->state == WM_STATECODE_BEACON_LOST) {
        return;
    }
    if (arg->state == WM_STATECODE_CONNECTED) {
        LOG((gWhConnectedMessage));
        Wh_SetState(WH_SYSSTATE_CONNECTED);
        if (!WH_StateInStartChildMP()) {
            LOG((gWh_StartChildMpFailedLog));
            Wh_SetState(WH_SYSSTATE_BUSY);
        } else {
            sOwnAid = arg->aid;
        }
        return;
    }
    if (arg->state == WM_STATECODE_CONNECT_START) {
        return;
    }
    if (arg->state == WM_STATECODE_DISCONNECTED) {
        LOG((gWhDisconnectedFromParentLog));
        Wh_SetError(WH_ERRCODE_DISCONNECTED);
        Wh_SetState(WH_SYSSTATE_ERROR);
        return;
    }
    if (arg->state == WM_STATECODE_DISCONNECTED_FROM_MYSELF) {
        return;
    }
    LOG((gWhUnknownStateFormat, arg->state, Wh_GetEventName(arg->state)));
    Wh_SetState(WH_SYSSTATE_ERROR);
}

/* Starts the child's exchange of packets. */
BOOL WH_StateInStartChildMP(void) {
    int result = WM_StartMP(WH_StateOutStartChildMP, gWhReceiveBuffer, (u16)sReceiveBytes,
                            gWhSendBuffer, sSendBytes, 1);
    if (result == WM_ERRCODE_OPERATING) {
        return TRUE;
    }
    Wh_SetError(result);
    return FALSE;
}

void WH_StateOutStartChildMP(union WmEvent *event) {
    WmPacketEvent *arg = &event->packet;
    int result;
    if (arg->error != WM_ERRCODE_SUCCESS) {
        if (arg->error == WM_ERRCODE_SEND_FAILED || arg->error == WM_ERRCODE_TIMEOUT ||
            arg->error == WM_ERRCODE_INVALID_POLLBITMAP) {
            return;
        }
        Wh_SetError(arg->error);
        Wh_Reset();
        return;
    }
    switch (arg->state) {
    case WM_STATECODE_MP_START:
        if (sRole == ROLE_KEY_CHILD) {
            if (sState == WH_SYSSTATE_KEYSHARING) {
                return;
            }
            if (sState == WH_SYSSTATE_CONNECTED) {
                if (WH_StateInStartChildKeyShare()) {
                    return;
                }
                LOG((gWhChildKeyShareFailedText));
                WH_Finalize();
                return;
            }
        } else if (sRole == ROLE_DATA_CHILD) {
            u16 aids = 3; /* the parent and one child */
            result = WM_StartDataSharing(&gWhDataSharing, SHARING_PORT, aids, 16, TRUE);
            if (result != WM_ERRCODE_SUCCESS) {
                Wh_SetError(result);
                WH_Finalize();
                return;
            }
            LOG((gWhDataSharingOkLog));
            Wh_SetState(WH_SYSSTATE_DATASHARING);
            return;
        }
        Wh_SetState(WH_SYSSTATE_CONNECTED);
        return;
    case WM_STATECODE_MPEND_IND:
    default:
        LOG((gWhUnknownIndicateLog, arg->state));
        return;
    case WM_STATECODE_MP_IND:
    case WM_STATECODE_MPACK_IND:
        return;
    }
}

/* Starts the child's key sharing. */
BOOL WH_StateInStartChildKeyShare(void) {
    int result;
    if (sState == WH_SYSSTATE_KEYSHARING) {
        return TRUE;
    }
    if (sState != WH_SYSSTATE_CONNECTED) {
        return FALSE;
    }
    Wh_SetState(WH_SYSSTATE_KEYSHARING);
    result = WM_StartKeySharing(&gWhKeySharingInfo, SHARING_PORT);
    if (result == WM_ERRCODE_SUCCESS) {
        return TRUE;
    }
    Wh_SetError(result);
    return FALSE;
}

/* Ends the child's key sharing. */
BOOL Wh_EndChildKeyShare(void) {
    int result;
    if (sState != WH_SYSSTATE_KEYSHARING) {
        return FALSE;
    }
    Wh_SetState(WH_SYSSTATE_BUSY);
    result = WM_EndKeySharing(&gWhKeySharingInfo);
    if (result != WM_ERRCODE_SUCCESS) {
        Wh_SetError(result);
        return FALSE;
    }
    if (!Wh_EndChildPackets()) {
        return FALSE;
    }
    return TRUE;
}

/* Ends the child's exchange of packets. */
BOOL Wh_EndChildPackets(void) {
    int result;
    Wh_SetState(WH_SYSSTATE_BUSY);
    result = WM_EndMP(Wh_OnChildPacketsEnded);
    if (result == WM_ERRCODE_OPERATING) {
        return TRUE;
    }
    Wh_SetError(result);
    return FALSE;
}

void Wh_OnChildPacketsEnded(union WmEvent *event) {
    WmEventHeader *arg = &event->head;

    if (arg->error != WM_ERRCODE_SUCCESS) {
        Wh_SetError(arg->error);
        WH_Finalize();
        return;
    }
    if (Wh_LeaveParent()) {
        return;
    }
    Wh_SetState(WH_SYSSTATE_ERROR);
}

/* Leaves the parent. */
BOOL Wh_LeaveParent(void) {
    int result;
    Wh_SetState(WH_SYSSTATE_BUSY);
    result = WM_Disconnect(Wh_OnParentLeft, 0);
    if (result == WM_ERRCODE_OPERATING) {
        return TRUE;
    }
    Wh_SetError(result);
    Wh_Reset();
    return FALSE;
}

void Wh_OnParentLeft(union WmEvent *arg) {
    if (arg->head.error != WM_ERRCODE_SUCCESS) {
        Wh_SetError(arg->head.error);
        return;
    }
    Wh_SetState(WH_SYSSTATE_IDLE);
}

BOOL Wh_StartReset(void) {
    int result;
    Wh_SetState(WH_SYSSTATE_BUSY);
    result = WM_Reset(Wh_OnReset);
    if (result == WM_ERRCODE_OPERATING) {
        return TRUE;
    }
    Wh_SetError(result);
    return FALSE;
}

void Wh_OnReset(union WmEvent *event) {
    WmEventHeader *arg = &event->head;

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
    DC_FlushRange(gWhSendBuffer, sSendBytes);
    result = WM_SetMPDataToPortEx(Wh_OnDataSent, done, (void *)data, size, 0xffff, PACKET_PORT, 2);
    if (result != WM_ERRCODE_OPERATING) {
        LOG((gWhSetMpDataFailedLog, Wh_GetErrorName(result)));
        return FALSE;
    }
    return TRUE;
}

void Wh_OnDataSent(union WmEvent *event) {
    WmSentEvent *arg = &event->sent;
    if (arg->error != WM_ERRCODE_SUCCESS && arg->error != WM_ERRCODE_SEND_FAILED) {
        Wh_SetError(arg->error);
        return;
    }
    if (arg->done != 0) {
        arg->done(arg->error == WM_ERRCODE_SUCCESS ? TRUE : FALSE);
    }
}

void Wh_OnPortEvent(union WmEvent *event) {
    WmPortEvent *arg = &event->port;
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

void Wh_OnEnded(union WmEvent *event) {
    WmEventHeader *arg = &event->head;

    if (arg->error != WM_ERRCODE_SUCCESS) {
        Wh_SetState(WH_SYSSTATE_FATAL);
        return;
    }
    Wh_SetState(WH_SYSSTATE_STOP);
}

void Wh_SetGameGroup(u32 gameGroup) {
    gWhParentParameters.gameGroup = gameGroup;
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

void Wh_ParentStub(struct ParentInfo *parent) {}

/* Measures how busy the channels are. */
BOOL Wh_MeasureChannels(void) {
    u16 mac[3];
    int result;
    u32 seed;
    OS_GetMacAddress((u8 *)mac);
    seed = *(u32 *)0x027ffc3c; /* frames since the start */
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
    if (result == WM_ERRCODE_OPERATING) {
        return TRUE;
    }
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
        if ((u32)channel > 16) {
            return NO_CHANNEL_LEFT;
        }
    }
    return (u16)Wh_StartMeasuring(Wh_OnChannelMeasured, channel);
}

void Wh_OnChannelMeasured(union WmEvent *event) {
    WmMeasureEvent *arg = &event->measure;
    int result;
    u16 load, channel;
    if (arg->error != WM_ERRCODE_SUCCESS) {
        Wh_SetError(arg->error);
        Wh_SetState(WH_SYSSTATE_ERROR);
        return;
    }
    LOG((gWhChannelLoadLog, arg->channel, arg->load));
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
    if (result != WM_ERRCODE_OPERATING) {
        Wh_SetState(WH_SYSSTATE_ERROR);
    }
}

int Wh_StartMeasuring(WmCallback callback, int channel) {
    return WM_MeasureChannel(callback, 3, 17, channel, 30);
}

/* The channel that was least busy. */
u16 Wh_ChooseChannel(void) {
    STOP_UNLESS(sState == WH_SYSSTATE_MEASURECHANNEL);
    Wh_SetState(WH_SYSSTATE_IDLE);
    sBestChannel = Wh_PickRandomChannel(sQuietChannels);
    LOG((gWhDecidedChannelFormat, sBestChannel));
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
    if (count <= 1) {
        return channel;
    }
    sRandom = sRandom * 69069 + 12345;
    pick = (count * (sRandom & 0xff)) >> 8;
    for (i = 0; i < 16; i++) {
        if (bitmap & 1) {
            if (pick == 0) {
                return i + 1;
            }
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
    gWhParentParameters.beaconInfo = 0;
    gWhParentParameters.beaconInfoSize = 0;
    sAcceptChild = 0;
    if (!Wh_StartManager()) {
        return FALSE;
    }
    return TRUE;
}

void Wh_OnIndication(union WmEvent *event) {
    WmEventHeader *arg = &event->head;

    if (arg->error == WM_ERRCODE_FIFO_ERROR) {
        Wh_SetState(WH_SYSSTATE_ERROR);
        OS_HaltForever();
    }
}

BOOL Wh_StartManager(void) {
    int result;
    Wh_SetState(WH_SYSSTATE_BUSY);
    result = WM_Initialize(gWhWmWork, Wh_OnManagerStarted, 0);
    if (result == WM_ERRCODE_OPERATING) {
        return TRUE;
    }
    Wh_SetError(result);
    Wh_SetState(WH_SYSSTATE_FATAL);
    return FALSE;
}

void Wh_OnManagerStarted(union WmEvent *event) {
    WmEventHeader *arg = &event->head;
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
    LOG((gWhReceiveBufferSizeLog, sReceiveBytes));
    LOG((gWhSendBufferSizeFormat, sSendBytes));
    sRole = mode;
    Wh_SetState(WH_SYSSTATE_BUSY);
    gWhParentParameters.groupId = sessionId;
    gWhParentParameters.channel = channel;
    gWhParentParameters.beaconInterval = WM_GetDispersionBeaconPeriod();
    gWhParentParameters.parentPacketSize = 16;
    gWhParentParameters.childPacketSize = 16;
    gWhParentParameters.maxChildren = 1;
    gWhParentParameters.unk16 = 0;
    gWhParentParameters.unk12 = 0;
    gWhParentParameters.openToChildren = 1;
    gWhParentParameters.sharesKeys = mode == ROLE_KEY_PARENT ? 1 : 0;
    switch (mode) {
    case ROLE_PACKET_PARENT:
    case ROLE_KEY_PARENT:
    case ROLE_DATA_PARENT:
        return Wh_SetParentParameters();
    }
    LOG((gWhUnknownConnectModeFormat, mode));
    return FALSE;
}

/* Starts as child of a parent found earlier. */
BOOL Wh_StartAsChild(int mode, const struct ParentInfo *parent) {
    STOP_UNLESS(sState == WH_SYSSTATE_IDLE);
    sReceiveBytes = 0xc0;
    sSendBytes = 0x20;
    LOG((gWhReceiveBufferSizeLog, sReceiveBytes));
    LOG((gWhSendBufferSizeFormat, sSendBytes));
    sRole = mode;
    Wh_SetState(WH_SYSSTATE_BUSY);
    switch (mode) {
    case ROLE_PACKET_CHILD:
    case ROLE_KEY_CHILD:
    case ROLE_DATA_CHILD:
        MI_CpuCopyBytes(parent, &gWhParentInfo.parent, 0xc0);
        DC_FlushRange(&gWhParentInfo.parent, 0xc0);
        DC_WaitWriteBufferEmpty();
        if (sMakeChildKey != 0) {
            return Wh_SetChildKey();
        }
        return WH_StateInStartChild();
    }
    LOG((gWhUnknownConnectModeFormat, mode));
    return FALSE;
}

void Wh_SetReceiver(ReceiveFunc callback) {
    sOnReceive = callback;
    if (WM_SetPortCallback(PACKET_PORT, Wh_OnPortEvent, 0) != WM_ERRCODE_SUCCESS) {
        Wh_SetState(WH_SYSSTATE_ERROR);
        LOG((gWhWmNotInitializedMessage));
    }
}

BOOL Wh_SendData(const void *data, int size, void (*done)(BOOL ok)) {
    return WH_StateInSetMPData(data, size, done);
}

void Wh_Reset(void) {
    if (!Wh_StartReset()) {
        Wh_SetState(WH_SYSSTATE_FATAL);
    }
}

/* Ends whatever is going on. */
void WH_Finalize(void) {
    if (sState == WH_SYSSTATE_IDLE) {
        LOG((gWh_AlreadyIdleLog));
        return;
    }
    LOG((gWh_FinalizeLogFormat, sState));
    if (sState != WH_SYSSTATE_KEYSHARING && sState != WH_SYSSTATE_DATASHARING &&
        sState != WH_SYSSTATE_CONNECTED) {
        Wh_SetState(WH_SYSSTATE_BUSY);
        Wh_Reset();
        return;
    }
    Wh_SetState(WH_SYSSTATE_BUSY);
    switch (sRole) {
    case ROLE_KEY_CHILD:
        if (!Wh_EndChildKeyShare()) {
            Wh_Reset();
        }
        break;
    case ROLE_PACKET_CHILD:
    case ROLE_DATA_CHILD:
        if (!Wh_EndChildPackets()) {
            Wh_Reset();
        }
        break;
    case ROLE_KEY_PARENT:
        if (!Wh_EndParentKeyShare()) {
            Wh_Reset();
        }
        break;
    case ROLE_PACKET_PARENT:
    case ROLE_DATA_PARENT:
        if (!WH_StateInEndParentMP()) {
            Wh_Reset();
        }
        break;
    }
}

BOOL Wh_End(void) {
    STOP_UNLESS(sState == WH_SYSSTATE_IDLE);
    Wh_SetState(WH_SYSSTATE_BUSY);
    if (WM_End(Wh_OnEnded) == WM_ERRCODE_OPERATING) {
        return TRUE;
    }
    Wh_SetState(WH_SYSSTATE_ERROR);
    return FALSE;
}

void Wh_OnGameInfoSet(union WmEvent *event) {
    WmEventHeader *arg = &event->head;

    if (arg->error != WM_ERRCODE_SUCCESS) {
        Wh_SetError(arg->error);
        Wh_SetState(WH_SYSSTATE_ERROR);
    }
}

/* Sets the information that the parent sends out with its beacon. */
void Wh_SetGameInfo(const void *info, BOOL open) {
    MIi_CpuCopy16(info, gWhGameInfo, 0x30);
    gWhParentParameters.beaconInfo = gWhGameInfo;
    gWhParentParameters.beaconInfoSize = 0x30;
    if (sState != WH_SYSSTATE_CONNECTED) {
        return;
    }
    WM_SetGameInfo(Wh_OnGameInfoSet, gWhGameInfo, 0x30, gWhParentParameters.gameGroup,
                   gWhParentParameters.groupId, open != 0 ? 1 : 0);
}
