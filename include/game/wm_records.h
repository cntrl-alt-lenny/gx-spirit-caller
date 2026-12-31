#ifndef GAME_WM_RECORDS_H
#define GAME_WM_RECORDS_H

typedef union WmEvent WmEvent;
typedef void (*WmCallback)(WmEvent *event);

/* WmInitCore queues ten 0x100-byte slots. WMi_SendCommand starts words at byte 4. */
typedef struct {
    unsigned short command;
    int arguments[63];
} WmCommandBuffer;

enum { WM_COMMAND_BUFFERS = 10 };
extern WmCommandBuffer gWmCommandBuffers[WM_COMMAND_BUFFERS];
extern void *gWmCommandBufferMessages[WM_COMMAND_BUFFERS];
WmCommandBuffer *WmGetCommandBuffer4Arm7(void);

/* WM_EVENT_PORT. gWmPortEvent_Mac and gWmPortEvent_Ssid are `mac` and `ssid` of one that WmReceiveFifo
 * builds itself. */
typedef struct {
    unsigned short command;
    unsigned short error;
    unsigned short state;       /* 0x04 */
    unsigned short port;        /* 0x06 */
    void *buffer;               /* 0x08: what was received, in the library's buffer */
    void *data;                 /* 0x0c: the part for this port */
    unsigned short length;      /* 0x10 */
    unsigned short aid;         /* 0x12: whom it is about */
    unsigned char mac[6];       /* 0x14 */
    unsigned short sequence;    /* 0x1a: 0xffff when nothing was received */
    int arg;                    /* 0x1c: from WM_SetPortCallback */
    unsigned short ownAid;      /* 0x20 */
    unsigned short connectedAids; /* 0x22 */
    unsigned char ssid[0x18];   /* 0x24 (guess) */
    unsigned short unk3c;       /* 0x3c: unk12 of the parent event, unk0c of the connect event */
    unsigned short unk3e;
    unsigned short unk40;       /* 0x40: own aid 0: the first of the event's two last numbers */
    unsigned short unk42;       /* 0x42: the other one */
} WmPortEvent;                  /* 0x44 bytes, cleared in WM_SetPortCallback */

/* WM_COMMAND_START_PARENT: also when children come and go. */
typedef struct {
    unsigned short command;
    unsigned short error;
    unsigned short unk04[2];
    unsigned short state;       /* 0x08 */
    unsigned char mac[6];       /* 0x0a */
    unsigned short aid;         /* 0x10 */
    unsigned short unk12;
    unsigned char ssid[0x18];   /* 0x14 (guess) */
    unsigned short unk2c;
    unsigned short unk2e;
} WmParentEvent;

/* WM_COMMAND_START_CONNECT: also when the connection ends. */
typedef struct {
    unsigned short command;
    unsigned short error;
    unsigned short unk04[2];
    unsigned short state;       /* 0x08 */
    unsigned short aid;         /* 0x0a: this console's */
    unsigned short unk0c;
    unsigned short statusCode;  /* 0x0e: after WM_ERRCODE_FAILED: the access point's reason */
    unsigned char mac[6];       /* 0x10 */
    unsigned short unk16;
    unsigned short unk18;
} WmConnectEvent;

/* WM_COMMAND_START_MP: also for every exchange of packets. WM_StartDCF's callback gets the same
 * layout, with a frame in `received`. */
typedef struct {
    unsigned short command;
    unsigned short error;
    unsigned short state;       /* 0x04 */
    unsigned short unk06;
    void *received;             /* 0x08: parent: a WmReceivedData */
} WmPacketEvent;

/* WM_COMMAND_DISCONNECT. */
typedef struct {
    unsigned short command;
    unsigned short error;
    unsigned short unk04[3];
    unsigned short aids;        /* 0x0a: disconnected */
} WmDisconnectEvent;

/* WM_COMMAND_SET_MP_DATA, and WM_EVENT_DATA_SENT. */
typedef struct {
    unsigned short command;
    unsigned short error;
    unsigned short unk04[3];
    unsigned short port;        /* 0x0a */
    unsigned short unk0c[7];
    unsigned short sequence;    /* 0x1a */
    WmCallback callback;        /* 0x1c: both from WM_SetMPDataToPortEx */
    union { void *arg; void (*done)(int ok); }; /* 0x20 */
} WmSentEvent;

/* WM_COMMAND_START_SCAN. */
typedef struct {
    unsigned short command;
    unsigned short error;
    unsigned short unk04[2];
    unsigned short state;       /* 0x08 */
    unsigned char mac[6];       /* 0x0a: the parent found */
    unsigned short unk10[3];
    unsigned char unk16[0x20];
    unsigned short infoSize;    /* 0x36 */
    union {
        unsigned int words[32];
        struct {
            unsigned short infoMark, unk02;
            unsigned int gameGroup;
            unsigned char unk08[3], infoFlags;
        } game;
    } info;                     /* 0x38: the parent's game information */
} WmScanEvent;                  /* 0xb8 bytes */

/* WM_COMMAND_START_SCAN_EX. */
typedef struct {
    unsigned short command;
    unsigned short error;
    unsigned short unk04[2];
    unsigned short state;       /* 0x08 */
    unsigned short channelList; /* 0x0a: bit n - 1: channel n was scanned */
    unsigned short unk0c;
    unsigned short count;       /* 0x0e: of the networks found */
    char *bssDescs[16];         /* 0x10 */
    unsigned short scanValues[16]; /* 0x50: WcmApEntry.scanValue */
} WmScanExEvent;                /* 0x70 bytes */

typedef struct WirelessReply {
    unsigned short command;
    unsigned short error;
    unsigned short unk04;
    unsigned short unk06;
    unsigned short state;
} WirelessReply;

typedef struct ScanResults {
    unsigned short command;
    unsigned short error;
    unsigned short unk04;
    unsigned short unk06;
    unsigned short state;
    unsigned short channelList;
    unsigned short unk0c;
    unsigned short networkCount;
    struct ScannedNetwork *networks[16];
    unsigned short signal[16];
} ScanResults;

/* WM_StartParent reports joins and departures. The console number selects a bit. */
typedef struct {
    unsigned short command;
    unsigned short failure;
    unsigned short unk04;
    unsigned short unk06;
    unsigned short event;
    unsigned char peerAddress[6];
    unsigned short consoleNumber;
} HostNotice;

typedef struct {
    unsigned short command;
    unsigned short error;
    unsigned short state;       /* 0x04: of the indications too */
} WmEventHeader;

/* WM_COMMAND_MEASURE_CHANNEL: how busy a channel is. */
typedef struct {
    unsigned short command;
    unsigned short error;
    unsigned short unk04[2];
    unsigned short channel;     /* 0x08 */
    unsigned short load;        /* 0x0a */
} WmMeasureEvent;

union WmEvent {
    WmEventHeader head;
    WirelessReply reply;        /* State at 0x08 in the settings callbacks. */
    HostNotice host;
    ScanResults networks;
    WmPortEvent port;
    WmParentEvent parent;
    WmConnectEvent connect;
    WmPacketEvent packet;
    WmDisconnectEvent disconnect;
    WmSentEvent sent;
    WmScanEvent scan;
    WmScanExEvent scanEx;
    WmMeasureEvent measure;
};

/* What a parent is told to be: WM_SetParentParameter. */
typedef struct WmParentParameter {
    void *beaconInfo;           /* 0x00 */
    unsigned short beaconInfoSize; /* 0x04 */
    unsigned short pad06;
    unsigned int gameGroup;     /* 0x08 */
    unsigned short groupId;     /* 0x0c: the temporary one; WM_GetNextTgid gives a new one */
    unsigned short openToChildren; /* 0x0e: bit 0 of the game information's flags */
    unsigned short maxChildren; /* 0x10 */
    unsigned short unk12;       /* 0x12: bit 1 */
    unsigned short sharesKeys;  /* 0x14: bit 2; both packets grow by it */
    unsigned short unk16;       /* 0x16: bit 3; 1 for download play */
    unsigned short beaconInterval; /* 0x18 */
    unsigned short unk1a[12];
    unsigned short channel;     /* 0x32 */
    unsigned short parentPacketSize; /* 0x34 */
    unsigned short childPacketSize; /* 0x36 */
    unsigned short unk38[4];
} WmParentParameter;            /* 0x40 bytes */

/* WM_StartScan. */
typedef struct WmScanParameter {
    void *foundParent;          /* 0x0: 0xc0 bytes for the parent found */
    unsigned short channel;     /* 0x4 */
    unsigned short time;        /* 0x6 */
    union {                     /* 0x8: all 0xff for any parent */
        unsigned char mac[6];
        unsigned short macWords[3];
    };
} WmScanParameter;

extern WmPortEvent gWmPortEvent;    /* the event for the ports */

#endif
