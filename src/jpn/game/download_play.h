/* game/download_play.h: download play (Mb_...): sends a program to consoles without the cartridge.
 *
 * This console is the parent and has up to 16 games in its list. It shows them in its beacons
 * (MbInfoSender). A child joins, sends an MbRequest in pieces, is accepted, gets the game's
 * MbLayout, asks for block after block and is told to start it at the end.
 *
 * Offsets are from this game's code; the names are ours. */
#ifndef GAME_DOWNLOAD_PLAY_H_
#define GAME_DOWNLOAD_PLAY_H_

#include "../game/wireless_library.h"

#define MB_GAME_COUNT 16
#define MB_CHILD_COUNT 15       /* their numbers are 1 to 15, their places in the arrays 0 to 14 */
#define MB_NO_GAME -1
#define MB_PORT 1
#define MB_NOTHING_TO_SEND 21   /* from the functions that send packets */
#define MB_PACKET_HEADER_SIZE 6 /* what the parent's packets have besides a block's data */
#define MB_ROM_HEADER_SIZE 0x160
#define MB_TRAILER_SIZE 0x88
#define MB_WORK_SIZE 0x7d00
#define MB_WORKER_SIZE 0x800
#define MB_BEACON_SIZE 0x70
#define MB_BEACON_DATA_SIZE 0x62

/* MbWork.childStates; also what the child event callback is told. */
enum {
    MB_CHILD_NONE = 0,
    MB_CHILD_PARENT_READY = 1,  /* only told, for number 0 */
    MB_CHILD_CONNECTED = 2,
    MB_CHILD_LEFT = 3,
    MB_CHILD_REFUSED = 4,
    MB_CHILD_ACCEPTED = 5,      /* gets the layout */
    MB_CHILD_DOWNLOADING = 6,
    MB_CHILD_DOWNLOADED = 7,
    MB_CHILD_BOOTING = 8,       /* gets the order to start */
    MB_CHILD_STARTED = 9,       /* it left while it was MB_CHILD_BOOTING; MB_CHILD_LEFT follows */
    MB_CHILD_ASKING = 10,       /* its MbRequest is here */
    MB_CHILD_GAME_FULL = 11,
    MB_CHILD_ENDED = 12,        /* only told, for number 0: download play has ended */
    MB_CHILD_ERROR = 13,        /* only told, with the error's number */
    MB_CHILD_WAITING = 14       /* has the layout, waits for the download */
};

/* MbWork.childRequests: what the program wants for a child. */
enum {
    MB_REQUEST_NONE = 0,
    MB_REQUEST_DOWNLOAD = 2,
    MB_REQUEST_ACCEPT = 3,
    MB_REQUEST_REFUSE = 4,
    MB_REQUEST_BOOT = 5
};

/* The actions of Mb_RequestChildAction. */
enum {
    MB_ACTION_REFUSE,
    MB_ACTION_ACCEPT,
    MB_ACTION_DOWNLOAD,
    MB_ACTION_BOOT
};

/* The first byte of the parent's packets. */
enum {
    MB_COMMAND_IDLE = 0,
    MB_COMMAND_CONNECTED = 1,
    MB_COMMAND_REFUSED = 2,
    MB_COMMAND_LAYOUT = 3,
    MB_COMMAND_BLOCK = 4,
    MB_COMMAND_BOOT = 5,
    MB_COMMAND_GAME_FULL = 6
};

/* The first byte of the children's packets. */
enum {
    MB_REPLY_REQUEST_PIECE = 7,
    MB_REPLY_LAYOUT_RECEIVED = 8,
    MB_REPLY_WANTED_BLOCK = 9,
    MB_REPLY_FINISHED = 10,
    MB_REPLY_NOTHING = 11
};

/* What MbLink.eventCallback is told. The data is the WmEvent unless noted. */
enum {
    MB_EVENT_CHILD_JOINED = 0,
    MB_EVENT_CHILD_LEFT = 1,
    MB_EVENT_PARENT_SENT = 2,
    MB_EVENT_PARENT_RECEIVED = 3, /* a WmReceivedData */
    MB_EVENT_PARENT_FOUND = 4,
    MB_EVENT_PARENT_NOT_FOUND = 5,
    MB_EVENT_CONNECTED = 6,
    MB_EVENT_CHILD_SENT = 8,
    MB_EVENT_CHILD_RECEIVED = 9,
    MB_EVENT_DISCONNECTED = 10,
    MB_EVENT_CONNECT_FAILED = 11,
    MB_EVENT_ENDED = 17,
    MB_EVENT_CHILD_SEND_FAILED = 18,
    MB_EVENT_PARENT_SEND_FAILED = 19,
    MB_EVENT_READY = 21,
    MB_EVENT_MAY_SEND = 25,     /* no data */
    MB_EVENT_BEACON_SENT = 28,
    MB_EVENT_BEACON_RECEIVED = 29, /* this and the next three: the library's indications */
    MB_EVENT_DISASSOCIATE = 31,
    MB_EVENT_REASSOCIATE = 32,
    MB_EVENT_AUTHENTICATE = 33,
    MB_EVENT_CHILD_SEND_TIMEOUT = 41,
    MB_EVENT_PARENT_QUEUE_FULL = 42,
    MB_EVENT_CALL_FAILED = 255, /* an MbFailedCall */
    MB_EVENT_WIRELESS_ERROR = 256
};

typedef struct {
    unsigned short command;     /* 0x0: WM_COMMAND_... */
    unsigned short result;      /* 0x2: WM_ERRCODE_... */
} MbFailedCall;

typedef struct MbPlayer {
    unsigned char colour : 4;
    unsigned char number : 4;   /* 0 for the parent */
    unsigned char nameLength;   /* 0x01 */
    unsigned short name[10];    /* 0x02 */
} MbPlayer;                     /* 0x16 bytes */

/* What the caller of Mb_RegisterGame describes. */
typedef struct MbProgram {
    const char *path;           /* 0x00 */
    const unsigned short *title; /* 0x04 */
    const unsigned short *description; /* 0x08 */
    const char *pictureFile;    /* 0x0c */
    const char *colourFile;     /* 0x10 */
    unsigned int gameId;        /* 0x14 */
    unsigned char maxPlayers;   /* 0x18 */
    unsigned char pad19[3];
    unsigned char unk1c[0x20];  /* 0x1c: copied to the end of the layout */
} MbProgram;                    /* 0x3c bytes */

/* The start of a DS program. Offsets are public knowledge. */
typedef struct {
    unsigned char unk00[0x20];
    unsigned int arm9Offset;    /* 0x20: in the file */
    unsigned int arm9Entry;     /* 0x24 */
    unsigned int arm9Address;   /* 0x28 */
    unsigned int arm9Size;      /* 0x2c */
    unsigned int arm7Offset;    /* 0x30 */
    unsigned int arm7Entry;     /* 0x34 */
    unsigned int arm7Address;   /* 0x38 */
    unsigned int arm7Size;      /* 0x3c */
    unsigned char unk40[0x20];
    unsigned int cardControl;   /* 0x60 */
    unsigned char unk64[0x1c];
    unsigned int usedSize;      /* 0x80: of the cartridge */
    unsigned char unk84[0xdc];
} MbRomHeader;                  /* 0x160 bytes */

/* Where the header of the running program is. */
#define MB_RUNNING_HEADER ((MbRomHeader *)0x027ffe00)

/* A part of the program: header, main and sub processor, in the order of gMbSegmentKinds. */
typedef struct {
    unsigned int loadAddress;   /* 0x0: where the child puts it at first */
    unsigned int address;       /* 0x4: where it belongs */
    unsigned int size;          /* 0x8 */
    unsigned int flags;         /* 0xc: bit 0: for the sub processor */
} MbSegment;

#define MB_SEGMENT_COUNT 3

/* Sent to a child that was accepted. */
typedef struct {
    unsigned int arm9Entry;     /* 0x00 */
    unsigned int arm7Entry;     /* 0x04 */
    unsigned int unk08;
    MbSegment segments[MB_SEGMENT_COUNT]; /* 0x0c */
    unsigned char trailer[MB_TRAILER_SIZE]; /* 0x3c: MbImage.trailer */
    unsigned char unkc4[0x20];  /* 0xc4: MbProgram.unk1c */
} MbLayout;                     /* 0xe4 bytes */

/* Which blocks belong to which part. */
typedef struct {
    unsigned int offsets[MB_SEGMENT_COUNT]; /* 0x00: of the part, if all lay behind each other */
    unsigned short firstBlocks[MB_SEGMENT_COUNT + 1]; /* 0x0c: the last is the number of blocks */
} MbBlockTable;                 /* 0x14 bytes */

/* From Mb_GetBlockRange. */
typedef struct {
    unsigned int loadAddress;   /* 0x0 */
    unsigned int size;          /* 0x4 */
    unsigned int offset;        /* 0x8: counted like MbBlockTable.offsets */
    signed char segment;        /* 0xc */
} MbBlock;

/* MbCacheBlock.state */
enum {
    MB_CACHE_FREE = 0,
    MB_CACHE_LOADING = 1,
    MB_CACHE_REPLACEABLE = 2,
    MB_CACHE_KEPT = 3
};

typedef struct {
    unsigned int start;         /* 0x0: in the archive */
    unsigned int size;          /* 0x4 */
    unsigned char *data;        /* 0x8 */
    int state;                  /* 0xc */
} MbCacheBlock;

#define MB_CACHE_BLOCK_COUNT 4

/* The parts of the program that are in memory. */
typedef struct {
    int delay;                  /* 0x00: calls to wait before the next block is loaded; 0 again when
                                 * something was found */
    unsigned char unk04[12];
    char archiveName[4];        /* 0x10 */
    int archiveNameLength;      /* 0x14 */
    unsigned char unk18[0x18];
    MbCacheBlock blocks[MB_CACHE_BLOCK_COUNT]; /* 0x30 */
} MbCache;                      /* 0x70 bytes */

/* The caller's buffer, filled by Mb_LoadGameImage. */
typedef struct MbImage {
    MbRomHeader header;         /* 0x000 */
    unsigned char trailer[MB_TRAILER_SIZE]; /* 0x160: what the file has at header.usedSize */
    MbCache cache;              /* 0x1e8 */
    unsigned int segmentStarts[4]; /* 0x258: in the archive, by MbBlock.segment */
    unsigned char data[1];      /* 0x268 */
} MbImage;

/* An open file of the card library, as far as it is used here. */
typedef struct MbFile {
    unsigned char unk00[8];
    const char *archive;        /* 0x08: starts with its name, up to 3 characters */
    unsigned char unk0c[0x18];
    int top;                    /* 0x24: in the archive */
    int bottom;                 /* 0x28 */
    int position;               /* 0x2c: in the archive */
    unsigned char unk30[0x18];
} MbFile;                       /* 0x48 bytes */

/* What the parent's beacons tell about a game. The first 0x358 bytes are sent in fragments, or
 * without the pictures from `owner` on. */
typedef struct MbGameInfo MbGameInfo;
struct MbGameInfo {
    unsigned char colours[0x20]; /* 0x000 */
    unsigned char picture[0x200]; /* 0x020 */
    MbPlayer owner;             /* 0x220 */
    unsigned char maxPlayers;   /* 0x236 */
    unsigned char pad237;
    unsigned short title[48];   /* 0x238 */
    unsigned short description[96]; /* 0x298 */
    unsigned char playerCount;  /* 0x358: with the parent */
    unsigned char pad359;
    unsigned short players;     /* 0x35a: bit 0 is the parent */
    unsigned short changedPlayers; /* 0x35c */
    MbPlayer members[MB_CHILD_COUNT]; /* 0x35e */
    unsigned char unk4a8[8];    /* 0x4a8: sent with every roster */
    unsigned short sentPlayers; /* 0x4b0 */
    unsigned char hasNoPicture; /* 0x4b2 */
    unsigned char id;           /* 0x4b3: from gMbNextGameInfoId */
    unsigned char version;      /* 0x4b4: one more with every change of the players */
    unsigned char gameIndex;    /* 0x4b5 */
    unsigned char pad4b6[2];
    unsigned int gameId;        /* 0x4b8 */
    MbGameInfo *next;           /* 0x4bc */
};                              /* 0x4c0 bytes */

typedef struct {
    MbLayout layout;            /* 0x000 */
    MbGameInfo info;            /* 0x0e4 */
    MbBlockTable blockTable;    /* 0x5a4 */
    const MbProgram *program;   /* 0x5b8 */
    MbImage *image;             /* 0x5bc */
    unsigned short currentBlock; /* 0x5c0: Mb_AdvanceBlockIndex moves it on before a send */
    unsigned short wantedBlock; /* 0x5c2: the highest number that a child asked for */
    unsigned short downloadingAids; /* 0x5c4 */
    unsigned short joinedAids;  /* 0x5c6: bit 0 is the parent */
    unsigned short changedAids; /* 0x5c8: since the last beacon */
    unsigned char isActive;     /* 0x5ca */
    unsigned char pad5cb;
    MbCache *cache;             /* 0x5cc */
    unsigned int *segmentStarts; /* 0x5d0 */
} MbGame;                       /* 0x5d4 bytes */

/* What a child tells when it asks for a game. */
typedef struct {
    unsigned int gameId;        /* 0x00 */
    MbPlayer player;            /* 0x04 */
    unsigned short unk1a;
    unsigned char gameIndex;    /* 0x1c */
} MbRequest;

#define MB_REQUEST_SIZE 29
#define MB_REQUEST_ROOM 0x1e    /* the pieces hold this much */

/* The children's requests while their pieces arrive. */
typedef struct {
    unsigned char pieces[MB_CHILD_COUNT][0x20]; /* 0x000 */
    unsigned int received[MB_CHILD_COUNT]; /* 0x1e0: bit per piece */
} MbPieces;                     /* 0x21c bytes */

/* gMbPieceSizes */
typedef struct {
    int size;                   /* 0x0: of a piece */
    int count;                  /* 0x4 */
    int total;                  /* 0x8 */
} MbPieceSizes;

/* A child's packet, decoded. */
typedef struct {
    unsigned char type;         /* 0x0: MB_REPLY_... */
    unsigned char unk01;
    union {
        unsigned short block;   /* MB_REPLY_WANTED_BLOCK; MB_REPLY_LAYOUT_RECEIVED: not used */
        struct {
            unsigned char index;
            unsigned char data[1];
        } piece;                /* MB_REPLY_REQUEST_PIECE */
    } body;                     /* 0x2 */
} MbReply;

/* For Mb_WriteParentCommand. */
typedef struct {
    unsigned char type;         /* 0x0: MB_COMMAND_... */
    unsigned short game;        /* 0x2: this and the next are only sent with MB_COMMAND_BLOCK */
    unsigned short block;       /* 0x4 */
} MbCommand;

/* Work for the loading thread. */
typedef struct MbTask MbTask;
struct MbTask {
    MbTask *next;               /* 0x00 */
    unsigned int isQueued : 1;  /* 0x04 */
    unsigned int priority : 31;
    int (*run)(MbTask *task);   /* 0x08: or 0; the result is not used */
    void (*done)(MbTask *task); /* 0x0c: called afterwards, or 0 */
    MbCacheBlock *block;        /* 0x10 */
    MbCache *cache;             /* 0x14 */
    unsigned char unk18[8];
};                              /* 0x20 bytes */

/* The loading thread's memory (gMbTaskWorker points to it); its stack follows. */
typedef struct {
    unsigned char thread[0xc0];
    MbTask *volatile head;      /* 0xc0 */
    MbTask lastTask;            /* 0xc4: ends the thread */
} MbWorker;                     /* 0xe4 bytes */

/* `data` depends on the state: the WmEvent, the MbPlayer for MB_CHILD_ASKING, the 16-bit number for
 * MB_CHILD_ERROR, else 0. */
typedef void (*MbChildEventCallback)(int child, int state, void *data);

typedef struct {
    unsigned char packet[0x400]; /* 0x0000: to be sent */
    unsigned char receiveBuffer[0xf00]; /* 0x0400 */
    MbPlayer owner;             /* 0x1300 */
    unsigned short isInitialized; /* 0x1316 */
    int blockSize;              /* 0x1318 */
    int isStartingPackets;      /* 0x131c: WM_StartMPEx was called, no event has come yet */
    int isLibraryKept;          /* 0x1320: the caller started the wireless library; it is neither
                                 * started nor ended here */
    unsigned char unk1324[0x1c];
    MbPlayer children[MB_CHILD_COUNT]; /* 0x1340 */
    unsigned short unk148a[MB_CHILD_COUNT]; /* MbRequest.unk1a */
    unsigned int gameIds[MB_CHILD_COUNT]; /* 0x14a8: what each child asks for */
    MbChildEventCallback childEventCallback; /* 0x14e4 */
    int childStates[MB_CHILD_COUNT]; /* 0x14e8: MB_CHILD_... */
    unsigned char gameCount;    /* 0x1524 */
    unsigned char currentGame;  /* 0x1525: whose turn it was last in Mb_SendGameBlock */
    signed char childGames[MB_CHILD_COUNT]; /* 0x1526: index, or MB_NO_GAME */
    unsigned char acceptedCount; /* 0x1535 */
    unsigned short acceptedAids; /* 0x1536 */
    MbPieces pieces;            /* 0x1538 */
    unsigned short childRequests[MB_CHILD_COUNT]; /* 0x1754: MB_REQUEST_... */
    MbPlayer askedPlayer;       /* 0x1772: result of Mb_GetChildUserInfo */
    MbGame games[MB_GAME_COUNT]; /* 0x1788 */
    int unk74c8;                /* 0x74c8: PXI_IsCallbackReady(15, 1) */
    unsigned char unk74cc[0x14];
    unsigned char worker[MB_WORKER_SIZE]; /* 0x74e0 */
    MbTask task;                /* 0x7ce0 */
} MbWork;                       /* MB_WORK_SIZE bytes */

/* gMbWork->games[index], written the way that gives the original's address arithmetic. */
#define MB_GAME(index) \
    (((MbWork *)((unsigned char *)gMbWork + (index) * (int)sizeof(MbGame)))->games[0])

/* A parent that was found by a child. */
typedef struct {
    unsigned char parent[0xc0]; /* 0x000: for WM_StartConnectEx (guess) */
    WmScanEvent event;          /* 0x0c0 */
    unsigned char pad178[8];
} MbFoundParent;                /* 0x180 bytes */

/* The connection, of a parent or a child. */
typedef struct {
    WmParentParameter parameter; /* 0x000 */
    unsigned char sendBuffer[0x400]; /* 0x040 */
    unsigned char scanBuffer[0xc0]; /* 0x440 */
    unsigned short parentPacketSize; /* 0x500 */
    unsigned short childPacketSize; /* 0x502 */
    unsigned char *receiveBuffer; /* 0x504: MbWork.receiveBuffer */
    WmCallback wirelessCallback; /* 0x508 */
    unsigned char isSending;    /* 0x50c */
    unsigned char isStarted;    /* 0x50d */
    unsigned char pad50e[10];
    unsigned short sendBufferSize; /* 0x518 */
    unsigned short receiveBufferSize; /* 0x51a */
    void (*eventCallback)(int event, void *data); /* 0x51c */
    unsigned short *parent;     /* 0x520: a child connects to it */
    unsigned short role;        /* 0x524: MB_ROLE_... */
    unsigned short isEnding;    /* 0x526 */
    unsigned short packetsStarted; /* 0x528 */
    unsigned short connectedAids; /* 0x52a: on a child 1 when it is connected */
    unsigned short unk52c;      /* 0x52c: 0: frequency 1 for WM_StartMPEx, else 0 */
    unsigned short unk52e;
    unsigned short unk530[20];  /* 0x530: Mb_InitWork writes the owner's name, up to 10 characters,
                                 * then from 0x538 on the list data_0210261c, up to 16 numbers;
                                 * Mb_StartWireless clears 0x548 */
    unsigned char unk558[0x88];
    unsigned short parentCount; /* 0x5e0: used records */
    unsigned short ownAid;      /* 0x5e2 */
    int isScanning;             /* 0x5e4 */
    int scansAllChannels;       /* 0x5e8 */
    int lastFound;              /* 0x5ec: record */
    unsigned char pad5f0[0x10];
    MbFoundParent records[16];  /* 0x600 */
} MbLink;                       /* 0x1e00 bytes */

enum {
    MB_ROLE_PARENT = 1,
    MB_ROLE_CHILD = 2
};

/* MbInfoSender.state */
enum {
    MB_INFO_IDLE = 1,           /* 0 is treated the same: the next game is chosen */
    MB_INFO_SELECTED = 2,
    MB_INFO_FRAGMENTS = 3,
    MB_INFO_FRAGMENTS_SENT = 4,
    MB_INFO_ROSTER = 5
};

/* data_021a9770: shows the games one after another, a part with every beacon. */
typedef struct {
    MbGameInfo *first;          /* 0x00 */
    MbGameInfo *current;        /* 0x04 */
    unsigned char *cursor;      /* 0x08: the next fragment */
    unsigned char state;        /* 0x0c: MB_INFO_... */
    unsigned char unk0d;
    unsigned char version;      /* 0x0e: MbGameInfo.version when the sending began */
    unsigned char fragmentIndex; /* 0x0f */
    unsigned char fragmentCount; /* 0x10 */
    unsigned char serial;       /* 0x11: one more with every beacon, 0 again for the next game */
} MbInfoSender;

#define MB_FRAGMENTS_WITH_PICTURE 9
#define MB_FRAGMENTS_WITHOUT_PICTURE 4
#define MB_ROSTER_PLAYERS 4     /* in one beacon */
#define MB_BEACON_ROSTER 2      /* MbBeacon.kind; else MbGameInfo.hasNoPicture */

/* gMbGameInfoBeacon: the part of a beacon that is ours. The checksum is over the bytes from 0x8 on;
 * gMbBeacon_Checksum (checksum), gMbGameInfoBeacon_FragmentData (fragment data) and gMbRosterPlayers (roster players) are
 * addresses in it. */
typedef struct {
    unsigned int gameId;        /* 0x00 */
    unsigned char kind : 2;     /* 0x04 */
    unsigned char gameIndex : 6;
    unsigned char id;           /* 0x05 */
    unsigned char version;      /* 0x06 */
    unsigned char serial;       /* 0x07 */
    unsigned short checksum;    /* 0x08 */
    unsigned char index;        /* 0x0a: fragment; roster: number of players */
    unsigned char count;        /* 0x0b: fragments */
    union {
        unsigned char fragmentSize; /* 0x0c */
        struct {
            unsigned short players; /* 0x0c */
            unsigned short changedPlayers; /* 0x0e */
            MbPlayer members[MB_ROSTER_PLAYERS]; /* 0x10: number 0 ends the list */
            unsigned char unk68[8]; /* 0x68: MbGameInfo.unk4a8 */
        } roster;
    } body;
} MbBeacon;                     /* MB_BEACON_SIZE bytes */

#define MB_CHECKSUM_SIZE 0x68

extern MbWork *gMbWork;
extern MbLink *gMbCommWork;
extern MbInfoSender data_021a9770;
extern MbBeacon gMbGameInfoBeacon;
extern unsigned short gMbBeacon_Checksum[];
extern unsigned int gMbRequestedGameMask;      /* games of which a child asked for a block */
extern int gMbGameInfoCallbackTiming;               /* 0: gMbGameInfoSendCallback is called before a roster, 1: after */
extern void (*gMbGameInfoSendCallback)(unsigned int gameId);
extern unsigned short gMbDmaChannel;    /* DMA channel */
extern unsigned int gMbWirelessBuffer;      /* the wireless library's memory */
extern WmScanParameter gMbScanParam;
extern MbPieces *gMbParentPieceBuffer;
extern MbPieceSizes gMbPieceSizes;

/* Numbers for WM_SetLifeTime. */
extern unsigned short data_0210260c;
extern unsigned short gMbLifeTimeParam2;
extern unsigned short gMbWmLifeTimeLastArg;
extern unsigned short gMbLifeTimeParam1;

/* For the program. `child` is 1 to 15. */
int Mb_InitWork(void *memory, MbPlayer *owner, unsigned int gameGroup, unsigned int groupId,
    unsigned int dma);
int Mb_SetTransferSizes(int parentPacketSize, int maxChildren);
int Mb_StartParent(int channel);
int Mb_LoadGameImage(MbFile *file, MbImage *image, unsigned int size);
int Mb_RegisterGame(MbProgram *program, MbImage *image);
int Mb_RequestChildAction(unsigned int child, unsigned int action);
void MB_DisconnectChild(unsigned int child);

/* Sending. The results are 0, MB_NOTHING_TO_SEND, or the error of the wireless library. */
int Mb_SendGameBlock(void);
int Mb_SendGameDescriptor(int children); /* sends a layout; `children` is not used */
int Mb_SendNextPacket(void);
int Mb_SendPacket(int size, int aids, void *packet);
int MBi_SendMP(void *data, int size, int aids);
int Mb_SendPortData(WmCallback callback, void *data, unsigned int size, int unused,
    unsigned short aids);
int Mb_CanSendPacket(void);
unsigned char *Mb_WriteParentCommand(MbCommand *command, unsigned char *packet);

/* Children. */
void Mb_HandleParentEvent(int event, void *data);
void Mb_ProcessChildPackets(WmReceivedData *received);
void Mb_HandleChildPacket(WmReceivedEntry *entry, unsigned int child);
unsigned char *Mb_DecodeChildPacket(unsigned char *packet, MbReply *reply, int child);
unsigned char *Mb_StoreChildPiece(unsigned char *reply, int child);
int Mb_HasAllPieces(int child);
void Mb_ClearChildPieces(int child);
void MBi_SetParentPieceBuffer(void *buffer);
void Mb_SetPieceSizes(int childPacketSize);
void Mb_SetChildState(int child, int state, void *data);
void Mb_SetChildEventCallback(MbChildEventCallback callback);
void Mb_NotifyChildEvent(int child, int state, void *data);
int Mb_IsValidChildId(unsigned int child);
void Mb_ReportError(int child, int error);
unsigned int Mb_GetLargerValue(unsigned int a, unsigned int b);

/* Games. */
void Mb_BuildGameLayout(MbLayout *layout, MbImage *image);
void Mb_SetSegmentLayout(MbRomHeader *header, const int *kind, MbSegment *segment, int *loadAddress);
int Mb_BuildBlockTable(MbBlockTable *table, MbLayout *layout);
int Mb_GetBlockRange(MbBlock *block, MbBlockTable *table, unsigned int number, MbLayout *layout);
void Mb_AdvanceBlockIndex(int game);

/* The loading thread and the cache. */
int Mb_ReadGameBlock(MbTask *task);
int Mb_ReadCacheRange(char *cache, int start, void *dst, unsigned int size);
void Mb_AddCacheRange(char *cache, int start, int size, unsigned char *data, int state);
void Mb_ResetCache(void *cache);
void Mb_ResetTask(void *task);
void Mb_QueueTask(MbTask *task, int (*run)(MbTask *task), void (*done)(MbTask *task),
    unsigned int priority);
int Mb_IsTaskBusy(int *task);   /* MbTask.isQueued */
int Mb_HasTaskWorker(void);
void Mb_StartTaskWorker(MbWorker *memory, int size);
void Mb_RunTaskWorker(void *worker);
void Mb_QueueShutdownTask(void (*done)(MbTask *task));

/* Game information. */
void Mb_BuildGameInfo(char *info, MbProgram *program, void *owner);
int Mb_ReadGameInfoFile(void *path, char *info, int isPicture);
void Mb_AppendGameInfo(MbGameInfo *info);
void Mb_UpdateRosterAndMemberMask(unsigned char *info, const void *children, int joinedAids, int changedAids);
void Mb_UpdateGameInfo(int gameGroup, unsigned short groupId, unsigned char flags);
int Mb_SelectGameInfo(void);
void Mb_StartGameInfoFragments(void);
void Mb_SendGameInfoFragment(int gameGroup, unsigned short groupId, unsigned char flags);
void Mb_RestartRosterUpdate(void);
void Mb_SendGameInfoUpdate(int gameGroup, unsigned short groupId, unsigned char flags);
unsigned short Mb_ComputeGameInfoChecksum(unsigned short *data, int size);
void MB_InitSendGameInfoStatus(void);
void MBi_ClearSendStatus(void);

/* The connection. */
int Mb_InitParentSession(int channel);
int Mb_StartWireless(void);
int Mb_HasStarted(void);
int Mb_CheckTransferBudget(unsigned int parentSize, unsigned int childSize, int childCount);
void Mb_HandleParentWirelessEvent(WmEvent *event);
void Mb_HandleChildWirelessEvent(WmEvent *event);
void Mb_HandleChildPortEvent(WmEvent *event);
void Mb_ReportWirelessError(unsigned short command, int result);
int Mb_SelectAllowedChannel(WmScanParameter *parameter);
void MBi_OnInitializeDone(void);
int MBi_CommEnd(void);
int MBi_CallReset(void);
void MBi_OnReset(MbTask *task);
int Mb_GetGameGroupId(void);        /* WmParentParameter.gameGroup */
unsigned short Mb_GetTemporaryGroupId(void);
unsigned char Mb_GetGameInfoFlags(void);
void MBi_SetScanParamAt6(unsigned int time); /* sets gMbScanParam.time */
unsigned int func_020a408c(void); /* a number from 0 to 19 for the beacon interval */

extern void OS_HaltForever(void);        /* stops the program */
extern void func_02094688(const void *src, void *dst, unsigned int size);

#endif /* GAME_DOWNLOAD_PLAY_H_ */
