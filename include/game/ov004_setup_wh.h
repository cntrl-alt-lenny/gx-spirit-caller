#ifndef OV004_SETUP_WH_H
#define OV004_SETUP_WH_H

/* The settings screen opens a wireless group and exchanges packets in rounds. */
#include "game/types.h"

/* WM_SetParentParameter reads 0x40 bytes. The caller supplies no extra data here. */
#include "game/wm_records.h"

typedef WmParentParameter HostSettings;

/* RadioSession.phase. gOv004_WhStateNames has the program's own names for 0 to 9. */
enum {
    RADIO_STOPPED = 0,
    RADIO_IDLE = 1,
    RADIO_WAITING = 3,          /* for the wireless library */
    RADIO_LINKED = 4,
    RADIO_PACKETS = 5,
    RADIO_KEYS = 6,
    RADIO_MEASURED = 7,         /* the load of the channels is known */
    RADIO_FAILED = 9,
    RADIO_FATAL = 10            /* the wireless could not be started or ended */
};

enum {
    HOST_WITH_KEYS = 2,
    HOST_WITH_PACKETS = 4
};

/* The handlers ignore codes 2 and 11 and log 12 and 13 as unknown. */
enum {
    HOST_READY = 0,
    HOST_IGNORED_2 = 2,
    CONSOLE_JOINED = 7,
    CONSOLE_LEFT = 9,
    EXCHANGE_READY = 10,
    EXCHANGE_IGNORED_11 = 11,
    EXCHANGE_UNKNOWN_12 = 12,
    EXCHANGE_UNKNOWN_13 = 13
};

#define RADIO_OK 0
#define RADIO_ACCEPTED 2
#define ALL_CHANNELS_MEASURED 24    /* from Ov004_MeasureNextWhChannel: no channel is left */

#include "game/wm_sharing.h"

typedef WmSharedSet PacketRound;
typedef WmDataSharing RoundQueue;

typedef struct RadioSession {
    HostSettings host;
    int phase;                  /* +40, index into the trace text table */
    int linkMode;
    u32 unk48;
    int (*allowJoin)(HostNotice *notice);
    u16 unk50;
    u16 onlineMask;             /* bit 0 starts set for the host */
    int lastFailure;
    u32 channelSeed;
    u16 chosenChannel;
    u16 lowestLoad;
    u16 bestChannelMask;        /* bit 0 is channel 1 */
    u8 unk62[0x1e];
    u8 driverWork[0xf00];       /* +80 */
    u8 outgoing[0xe0];
    u8 incoming[0x240];
    int outgoingBytes;
    int incomingBytes;
    u8 unk12a8[0x100];
    int unk13a8;
    int (*prepareKey)(void *dest, struct RadioSession *session);
    int unk13b0;
    u8 unk13b4[0xc];
    u8 networkKey[0x20];
    RoundQueue packets;         /* +13e0 */
    PacketRound latest;         /* +1c00 */
    RoundQueue keys;            /* +1e00 */
} RadioSession;

typedef void (*RadioLog)(u32 category, const char *message, ...);

extern RadioSession *gOv004_WhWork;
extern RadioLog gOv004_WhTrace;

#define RADIO_LOG_BIT 0x8000000

extern char gOv004_WhUnknownIndicateText[32];    /* "unknown indicate, state = %d\n" */

/* Keeps the failure code until the session enters a failed phase. */
extern void Ov004_SetWhError(int value);
/* Logs the old and new phases. */
extern void Ov004_SetWhState(int state);

#endif
