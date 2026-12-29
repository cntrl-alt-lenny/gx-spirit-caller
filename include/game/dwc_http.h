/* game/dwc_http.h: the Wi-Fi library's HTTP request, its login and its connection check.
 *
 * Each of the three lives in one block from the caller's allocator. The block starts with the
 * stack of its own thread. Member names come from the strings the game sends or passes to the
 * allocator ("ALLOC http->lowrecvbuf", "FREE result->entry[i].label", "devtime"). */
#ifndef GAME_DWC_HTTP_H_
#define GAME_DWC_HTTP_H_

#include "game/dwc_console_id.h"
#include "game/dwc_net_check_config.h"
#include <nitro/os_thread.h>

#define DWC_THREAD_STACK_SIZE 0x1000
#define DWC_THREAD_PRIORITY 0x10

/* ---- The HTTP request ---- */

/* Request line of DwcHttpParams.method. */
enum {
    DWC_HTTP_POST = 0,
    DWC_HTTP_GET = 1
};

/* DwcHttp.result. 4 is not used by the code seen. */
enum {
    DWC_HTTP_OK = 0,
    DWC_HTTP_ERROR_INIT = 1,    /* no memory or a bad URL */
    DWC_HTTP_ERROR_RESOLVE = 2, /* no address for the host */
    DWC_HTTP_ERROR_CONNECT = 3,
    DWC_HTTP_ERROR_SEND = 5, /* nothing sent, or our own address is gone */
    DWC_HTTP_ERROR_TIMEOUT = 6,
    DWC_HTTP_STOPPED = 7, /* DwcHttp_StopRequestThread */
    DWC_HTTP_DONE = 8     /* the receive loop ended; the reply may be cut short */
};

/* What DwcHttp_InitRequest is given; the request keeps a copy. */
typedef struct DwcHttpParams {
    char *url;              /* 0x00 */
    int method;             /* 0x04: DWC_HTTP_POST or DWC_HTTP_GET */
    int recvSize;           /* 0x08: first size of the reply buffer */
    DwcHttpAllocFunc alloc; /* 0x0c */
    DwcHttpFreeFunc free;   /* 0x10 */
    /* 0x14: set to 1 for a login URL that is not the usual one; never set back to 0 */
    int otherServer;
    int timeout;            /* 0x18: milliseconds; 60000 when 0 or less */
} DwcHttpParams;            /* 0x1c */

/* A block that can grow: DwcHttp_AllocateBuffer, DwcHttp_GrowBuffer. */
typedef struct DwcHttpBuffer {
    char *buffer; /* 0x00 */
    char *cur;    /* 0x04: where the next byte goes */
    char *end;    /* 0x08: buffer + size */
    int size;     /* 0x0c */
} DwcHttpBuffer;

/* One named value of the reply, both texts allocated. */
typedef struct DwcHttpField {
    char *label;
    char *value;
} DwcHttpField;

#define DWC_HTTP_FIELD_COUNT 0x20

/* The list that DwcHttp_ParseResponse fills. */
typedef struct DwcHttpResult {
    DwcHttpField *entry;
    int capacity;
    int count;
} DwcHttpResult;

#define DWC_HTTP_RECV_SOCKET_SIZE 0xb68
#define DWC_HTTP_SEND_SOCKET_SIZE 0x5ea

/* DwcHttp_RegisterSocket passes this layout to CPS_SocRegister. */
struct CpsSocket;
typedef struct DwcHttpSocket {
    OSThread *thread;
    int wait;
    u8 state, useSsl;
    u16 localPort;
    void *ssl; /* 0x0c: the DwcHttpSsl of an https request */
    u32 connectTick, localAddress;
    u16 remotePort, setRemotePort;
    u32 remoteAddress, setRemoteAddress;
    u32 receiveSequence, sendSequence;
    u16 peerWindow, peerMss;
    u32 peerAck, segmentCount;
    int (*udpCallback)(void *data, u32 size, struct CpsSocket *socket);
    int lowRecvBufSize; /* 0x3c */
    char *lowRecvBuf;   /* 0x40 */
    u32 receiveLength;
    int lowSendBufSize; /* 0x48 */
    char *lowSendBuf;   /* 0x4c */
    int extraRecvBufferSize;
    char *extraRecvBufferData;
    int writeBufferSize;
    u8 *pendingData;
    u32 pendingLength;
} DwcHttpSocket; /* 0x64 */

/* The secure connection's work, cleared before each https request. */
typedef struct DwcHttpSsl {
    u8 unk000[0x800];
    char *serverName; /* 0x800: the host */
    u8 unk804[0xc];
    /* 0x810: rcv_certificate calls it for each certificate; its result replaces `errors` */
    unsigned int (*filterErrors)(unsigned int errors, void *context, int certIndex);
    u8 unk814[0x1c];
} DwcHttpSsl; /* 0x830 */

/* 0x1c10 bytes: DwcNetCheck_StartCheck allocates it, DwcHttp_InitRequest clears it. */
typedef struct DwcHttp {
    u8 threadStack[DWC_THREAD_STACK_SIZE];
    u8 ready; /* 0x1000: 0xff once DwcHttp_InitRequest has succeeded */
    u8 pad1001[3];
    DwcHttpParams params; /* 0x1004 */
    int result;           /* 0x1020: DWC_HTTP_... */
    char url[0x100];      /* 0x1024: a copy of params.url, cut into host and path */
    char *host;           /* 0x1124 */
    char *path;           /* 0x1128 */
    int secure;           /* 0x112c: 1 for https */
    u16 port;             /* 0x1130 */
    u8 pad1132[2];
    DwcHttpSocket socket; /* 0x1134 */
    DwcHttpSsl ssl;       /* 0x1198 */
    char *lowRecvBuf;     /* 0x19c8 */
    char *lowSendBuf;     /* 0x19cc */
    unsigned int randomSeed[8];  /* 0x19d0 */
    int formFieldCount;   /* 0x19f0 */
    DwcHttpBuffer request; /* 0x19f4 */
    DwcHttpBuffer reply;   /* 0x1a04 */
    OSMutex lengthMutex;   /* 0x1a14: around contentLength and bodyLength */
    int contentLength;     /* 0x1a2c: -1 until the reply's header names it */
    int bodyLength;        /* 0x1a30: bytes of the body so far */
    DwcHttpField entry[DWC_HTTP_FIELD_COUNT]; /* 0x1a34 */
    OSThread thread;                          /* 0x1b34 */
    OSMutex stopMutex;                        /* 0x1bf4 */
    int stop;                                 /* 0x1c0c: 1 asks the thread to give up */
} DwcHttp;

/* ---- The login ---- */

/* The console's Wi-Fi record, from DWCi_BM_GetWiFiInfo. */
typedef DwcConsoleId DwcWifiInfo;

/* The device's fields of a login request, as texts; DwcAuth_FormatDeviceFields fills them. */
typedef struct DwcAuthDeviceFields {
    char userid[14];  /* 0x00 */
    char passwd[7];   /* 0x0e */
    char gamecd[5];   /* 0x15 */
    char makercd[3];  /* 0x1a */
    char unitcd[2];   /* 0x1d */
    char macadr[13];  /* 0x1f */
    char lang[3];     /* 0x2c */
    char birth[5];    /* 0x2f */
    char devtime[13]; /* 0x34 */
    char bssid[13];   /* 0x41 */
    char ssid[0x21];  /* 0x4e */
    char apinfo[14];  /* 0x6f */
    u8 pad7d;
    u16 devname[11]; /* 0x7e */
} DwcAuthDeviceFields; /* 0x94 */

/* What DwcAuth_StartRequest is given. */
typedef struct DwcAuthConfig {
    u16 ingamesn[26];       /* 0x00: wide text */
    char gsbrcd[12];        /* 0x34 */
    DwcHttpAllocFunc alloc; /* 0x40 */
    DwcHttpFreeFunc free;   /* 0x44 */
} DwcAuthConfig;            /* 0x48 */

/* What DwcAuth_CopyResult hands out. */
typedef struct DwcAuthResult {
    /* 0x000: 20000 + returncd, 23000 + HTTP status, or a library number from 20100;
     * DwcAuth_CopyResult negates those from 20100 on */
    int code;
    char returncd[4];   /* 0x004 */
    char datetime[15];  /* 0x008 */
    char locator[0x33]; /* 0x017 */
    char token[0x12d];  /* 0x04a */
    char challenge[9];  /* 0x177 */
    char cookie[0x41];  /* 0x180: the reply's "Set-Cookie" */
    u8 pad1c1[3];
} DwcAuthResult; /* 0x1c4 */

#define DWC_AUTH_CODE_ERROR 20100

/* DwcAuth.status, the values whose meaning the code shows. */
enum {
    DWC_AUTH_ERROR_MEMORY = 2,
    DWC_AUTH_ERROR_REQUEST = 4,
    DWC_AUTH_ERROR_RESOLVE = 9,
    DWC_AUTH_ERROR_CONNECT = 11,
    DWC_AUTH_STOPPED = 20,
    DWC_AUTH_DONE = 21,
    DWC_AUTH_NOT_STARTED = 22
};

typedef struct DwcAuth {
    u8 threadStack[DWC_THREAD_STACK_SIZE];
    u8 unk1000[4];
    int status;           /* 0x1004: DwcAuth_GetStatus */
    DwcAuthResult result; /* 0x1008 */
    DwcAuthConfig config; /* 0x11cc */
    u8 unk1214[0x100];
    DwcHttp *http;   /* 0x1314: the caller's block */
    OSThread thread; /* 0x1318 */
    OSMutex mutex;   /* 0x13d8: around status and stop */
    int stop;        /* 0x13f0 */
} DwcAuth;           /* 0x13f4 */

/* ---- The connection check ---- */

/* DwcNetCheck.status; anything but RUNNING ends the check. */
enum {
    DWC_NETCHECK_RUNNING = 0,
    DWC_NETCHECK_ERROR_REQUEST = 1,
    DWC_NETCHECK_ERROR_REPLY = 2,
    DWC_NETCHECK_ERROR_CONNECT = 3,
    DWC_NETCHECK_ERROR_MEMORY = 4,
    DWC_NETCHECK_ERROR_AUTH_START = 5,
    DWC_NETCHECK_ERROR_AUTH = 6,
    DWC_NETCHECK_HOTSPOT_ANSWERED = 7, /* "HotSpotResponse" was sent */
    DWC_NETCHECK_ERROR_FIELD = 8,      /* a field could not be added */
    DWC_NETCHECK_ERROR_PARSE_REPLY = 9,
    DWC_NETCHECK_ERROR_HTTP_STATUS = 10,
    DWC_NETCHECK_CONNECTED = 11
};

typedef struct DwcNetCheck {
    u8 threadStack[DWC_THREAD_STACK_SIZE];
    int status;    /* 0x1000: DWC_NETCHECK_... */
    int errorCode; /* 0x1004: 0 on success, -1 to -7 by stage, or the login's code */
    u8 unk1008[0x100];
    DwcNetCheckConfig config; /* 0x1108 */
    /* 0x1114: the whole reply of a redirect (302), status and headers included */
    char *body302;
    /* 0x1118: the whole reply from the address the login server named */
    char *bodyWayport;
    OSThread thread;          /* 0x111c */
    OSMutex mutex;            /* 0x11dc: around status */
} DwcNetCheck;                /* 0x11f4 */

/* ---- Data ---- */

extern DwcAuth *gDwcAuthWork;         /* the login's block, or 0 */
extern DwcNetCheck *gDwcNetCheckWork;     /* the connection check's block, or 0 */
extern DwcHttp *gDwcNetCheckHttp;         /* the connection check's request */
extern DwcWifiInfo gDwcAuthWifiInfo;      /* the login's copy of the console's record */
extern DwcHttpParams gDwcAuth_HttpParams;    /* the parameters of a request to the login server */

/* ---- Functions ---- */

void DWCi_BM_GetWiFiInfo(struct DwcConsoleId *info);

/* Sleeps a moment between steps of the request thread; 0 when it has been asked to stop. */
int DwcHttp_SleepUnlessCancelled(DwcHttp *http);
char *DwcHttp_FindField(DwcHttp *http, const char *label);

int DwcHttp_InitRequest(DwcHttp *http, DwcHttpParams *params);
int DwcHttp_FormatRequest(DwcHttp *http);
void DwcHttp_RegisterSocket(DwcHttp *http);
int DwcHttp_ResolveHost(DwcHttp *http);
int DwcHttp_FinishHeaders(DwcHttp *http);
int DwcHttp_InsertHeader(DwcHttp *http, const char *name, const char *value);
int DwcHttp_AppendFormField(DwcHttp *http, const char *name, const void *src, unsigned int size);
void DwcHttp_StartRequestThread(DwcHttp *http, int priority);
void DwcHttp_RunRequestThread(DwcHttp *http);
void DwcHttp_StopRequestThread(DwcHttp *http);
int DwcHttp_AllocateBuffer(DwcHttp *http, DwcHttpBuffer *buf, int size);
int DwcHttp_GrowBuffer(DwcHttp *http, DwcHttpBuffer *buf, int extra);
int DwcHttp_ParseResponse(DwcHttp *http, int statusOnly);
int DwcHttp_AddResponseField(DwcHttp *http, DwcHttpResult *result, const char *label,
                             const char *value);
void DwcHttp_FreeResponseFields(DwcHttp *http, DwcHttpField *entry, int count);
int DwcHttp_CopyField(DwcHttp *http, const char *label, char *dst, int size);
int DwcHttp_DecodeField(DwcHttp *http, const char *label, char *buf, unsigned int size);
void DwcHttp_CleanupRequest(DwcHttp *http);

int DwcAuth_StartRequest(DwcAuthConfig *config, DwcHttp *http);
int DwcAuth_SendRequest(int readWifiInfo);
int DwcAuth_AppendRequestFields(DwcHttp *http, const DwcAuthDeviceFields *fields, int withSsid);
int DwcAuth_FormatDeviceFields(DwcAuthDeviceFields *out, DwcWifiInfo *info);
void DwcAuth_StartWorker(void);
void DwcAuth_WaitForWorker(void);
void DwcAuth_StopWorker(void);
int DwcAuth_GetStatus(void);
void DwcAuth_FreeResources(void);

int DwcNetCheck_StartCheck(DwcNetCheckConfig *config);
void DwcNetCheck_StartWorker(void);
void DwcNetCheck_RunWorker(void);
void DwcNetCheck_StopWorker(void);
void DwcNetCheck_FreeResources(void);
int DwcNetCheck_GetStatus(void);
void DwcNetCheck_SetStatus(int status);

extern int DwcAuth_BuildRequestFields(DwcHttp *http, const char *gsbrcd, const u16 *ingamesn);
extern void DwcAuth_CopyResult(DwcAuthResult *out);
extern int DwcAuth_LoadDeviceFields(DwcAuthDeviceFields *out);
extern int DwcAuth_ParseReply(void);
extern int DwcAuth_ProcessReply(void);
extern void DwcAuth_RunWorker(void);
extern int DwcAuth_SaveWiFiId(DwcWifiInfo *info, void *page);
extern int DwcAuth_SetServerTimeOffset(const char *s);
extern void DwcAuth_SetServerUrl(void *p);
extern void DwcAuth_SetStatus(int status);
extern int DwcHttp_AppendRequestText(DwcHttp *http, const char *s);
extern void DwcHttp_CleanupBuffer(DwcHttp *http, DwcHttpBuffer *buf);
extern unsigned int DwcHttp_ClearErrorBit15(unsigned int errors, void *context, int certIndex);
extern int DwcHttp_ParseHeaderLengths(DwcHttp *self);
extern int DwcHttp_ParseUrl(DwcHttp *self, const char *text);

extern DwcHttpParams gDwcNetCheckHttpParam;
extern DwcAuthConfig gDwcNetCheckAuthConfig;

#endif
