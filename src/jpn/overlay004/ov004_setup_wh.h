#ifndef OV004_SETUP_WH_H
#define OV004_SETUP_WH_H

/* The settings screen opens a wireless group and exchanges packets in rounds. */
#include "game/types.h"

/* WM_SetParentParameter reads 0x40 bytes. The caller supplies no extra data here. */
typedef struct {
    u32 *extraData;
    u16 extraBytes;
    u16 unk06;
    u32 gameNumber;
    u16 groupNumber;
    u16 unk0e;                  /* set to 1 */
    u16 unk10;                  /* set to 2 */
    u16 unk12;
    u16 includeKeys;            /* adds 0x2a and 6 to the two size checks */
    u16 unk16;
    u16 announceInterval;       /* WM_GetDispersionBeaconPeriod returns 200 to 219 */
    u8 unk1a[0x18];
    u16 radioChannel;
    u16 groupBytes;             /* 0xd0 for the round */
    u16 replyBytes;             /* 0x44 per console */
    u8 unk38[8];
} HostSettings;

enum {
    RADIO_WAITING = 3,
    RADIO_LINKED = 4,
    RADIO_PACKETS = 5,
    RADIO_KEYS = 6,
    RADIO_FAILED = 9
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

/* WM_StartParent reports joins and departures. The console number selects a bit. */
typedef struct {
    u16 unk00;
    u16 failure;
    u16 unk04;
    u16 unk06;
    u16 event;
    u8 peerAddress[6];
    u16 consoleNumber;
} HostNotice;

/* WM_StartMP reports its event at +4 instead of +8. */
typedef struct {
    u16 unk00;
    u16 failure;
    u16 event;
} ExchangeNotice;

/* The host clears a bit for each reply. Before sending it replaces the first
 * mask with the participants. The second mask marks the slots filled in. */
typedef struct {
    u16 pendingOrMembers;
    u16 filledMask;
    u16 payload[254];
} PacketRound;

/* WM_StartDataSharing clears 0x820 bytes. WM_StartKeySharing uses the same
 * layout with two bytes per console. All three positions wrap after slot 3. */
typedef struct {
    PacketRound rounds[4];
    u16 roundTags[4];           /* +800, callback value shifted right by one */
    u16 fillSlot;
    u16 sendSlot;               /* host records completions, guest queues replies */
    u16 takeSlot;
    u16 memberMask;
    u16 bytesPerConsole;        /* +810 */
    u16 consoleCount;
    u16 roundBytes;             /* includes both masks */
    u16 packetPort;
    u16 twoRoundsAhead;
    u16 lastTag;
    u16 transferStatus;         /* 1 running, 4 retry, 5 failed */
    u16 unk81e[1];
} RoundQueue;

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

extern const char gOv004_WhUnknownIndicateText[];    /* "unknown indicate, state = %d\n" */

/* Keeps the failure code until the session enters a failed phase. */
extern void Ov004_SetWhError(int error);
/* Logs the old and new phases. */
extern void Ov004_SetWhState(int state);

#endif
