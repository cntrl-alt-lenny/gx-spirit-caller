/* game/card_service.h: the game card's reader (CARD_...): reading the ROM and the backup memory.
 *
 * One operation runs at a time. Callers take the card first with CARDi_LockResource. The backup
 * memory is reached through the other processor, which reads a CardRequest. Offsets are from this
 * game's code, the names are ours. */
#ifndef GAME_CARD_SERVICE_H_
#define GAME_CARD_SERVICE_H_

#include <nitro/os_thread.h>

/* CardService.flags */
enum {
    CARD_FLAG_INITIALIZED = 1,
    CARD_FLAG_SETUP_BEGUN = 2,      /* CARDi_Request has begun to send the first one, command 0 */
    CARD_FLAG_BUSY = 4,
    CARD_FLAG_TASK_SET = 8,
    CARD_FLAG_REQUEST_SENT = 0x20,  /* until the other processor answers */
    CARD_FLAG_CANCELLED = 0x40
};

/* CardService.resource */
enum {
    CARD_RESOURCE_NONE,
    CARD_RESOURCE_ROM,          /* CARD_LockRom */
    CARD_RESOURCE_BACKUP        /* Cartridge_LockBackup */
};

#define CARD_NO_HOLDER (-3)

/* CardRequest.result, besides 0 */
#define CARD_RESULT_CANCELLED 7

/* The requests of CARDi_Request */
enum {
    CARD_REQUEST_IDENTIFY = 2,
    CARD_REQUEST_READ = 6,
    CARD_REQUEST_VERIFY = 9
};

/* CardService.backupMode: what CARDi_RequestStreamCommandCore does with the data */
enum {
    CARD_MODE_READ,
    CARD_MODE_WRITE,
    CARD_MODE_WRITE_VERIFY,
    CARD_MODE_DIRECT            /* the addresses go to the other processor as they are */
};

/* pageSize and addressBytes are guesses from the values for each kind of chip (kind 3 has its whole
 * capacity as pageSize). In this program only Cartridge_SetBackupParameters reads one of them: it
 * copies pageSize to sectorSize for kind 1. */
typedef struct {
    u32 capacity, sectorSize, pageSize, addressBytes;
    u32 unk28, unk2c, unk30, unk34, unk38, unk3c, unk40, unk44;
    unsigned char unk48;
    char pad49[3];
    u32 flags;
    char pad50[0x10];
} BackupSpec;

/* Read by the other processor. */
typedef struct {
    int result;                 /* 0x00: 0 is success */
    int backupType;             /* 0x04: Cartridge_SetBackupParameters */
    int unk08;
    unsigned int source;        /* 0x0c */
    unsigned int dest;          /* 0x10 */
    unsigned int size;          /* 0x14 */
    /* Keep the fields on one base. A separate pointer changes the stores. */
    union {
        BackupSpec spec;        /* 0x18, filled by Cartridge_SetBackupParameters */
        struct {
            unsigned int capacity;
            int sectorSize;     /* 0x1c, read by CARD_GetBackupSectorSize */
            int unk20[16];
        };
    };
} CardRequest;                  /* 0x60 bytes: gCardRequest ends where gCartridgeState starts */

typedef struct CardService {
    CardRequest *request;
    int requestNumber;          /* 0x004: of the last CARDi_Request */
    volatile int holderId;      /* 0x008: lock number, or CARD_NO_HOLDER */
    volatile int lockDepth;     /* 0x00c: how often the holder has locked it */
    OSThreadQueue lockQueue;    /* 0x010 */
    int resource;               /* 0x018: CARD_RESOURCE_... */
    unsigned int source;        /* 0x01c: these three move on while data is copied */
    unsigned int dest;          /* 0x020 */
    unsigned int remaining;     /* 0x024 */
    int dma;                    /* 0x028: above 3 or negative: not used */
    int backupRequest;          /* 0x02c: these three: CARDi_RequestStreamCommand */
    int backupTries;            /* 0x030 */
    int backupMode;             /* 0x034 */
    void (*callback)(void *arg); /* 0x038 */
    void *callbackArg;          /* 0x03c */
    void (*task)(struct CardService *service); /* 0x040: what the thread runs next */
    OSThread taskThread;        /* 0x044 */
    OSThread *requestThread;    /* 0x104: woken by the other processor's answer */
    int taskPriority;           /* 0x108 */
    OSThreadQueue busyQueue;    /* 0x10c: waiting until CARD_FLAG_BUSY is off */
    volatile unsigned int flags; /* 0x114: CARD_FLAG_... */
    int unk118[2];
    unsigned char buffer[0x100]; /* 0x120: for the backup memory */
    unsigned char taskStack[0x400]; /* 0x220 */
} CardService;                  /* 0x620 bytes */

typedef struct CardRomReader {
    void (*read)(struct CardRomReader *reader);
    unsigned int ctrl;
    unsigned int cachedAddress;
    unsigned char pad0c[0x14];
    union {
        unsigned int words[0x80];
        unsigned char bytes[0x200];
    } cache;
} CardRomReader;

extern CardRomReader gCardRomReader;
extern CardService gCartridgeState;
extern CardRequest gCardRequest;

void CARDi_InitCommon(void);
void CARDi_TaskThread(void);
void CARDi_OnFifoRecv(int tag, int data, int flag); /* flag: bit 5 of the FIFO word */
void CARDi_LockResource(int lockId, int resource);
void CARDi_UnlockResource(int lockId, int resource);
void CARD_Enable(int enabled);
void CARD_InitPulledOutCallback(void);
void *CARDi_GetRomAccessor(void);

extern void CARD_CheckEnabled(void);
extern int CARD_GetBackupSectorSize(void);
extern void CARD_Init(void);
extern int CARD_IsPulledOut(void);
extern void CARD_LockRom(unsigned short lockId);
extern void CARD_TerminateForPulledOut(void);
extern void CARD_UnlockRom(unsigned short lockId);
extern void CARD_WaitRomAsync(void *p);
extern void CARDi_CheckPulledOutCore(unsigned int value);
extern void CARDi_OnReadCard(void);
extern void CARDi_PulledOutCallback(int tag, unsigned int data, int flag);
extern void CARDi_ReadCard(CardRomReader *req);
extern int CARDi_ReadFromCache(CardRomReader *request);
extern void CARDi_ReadRom(unsigned int a, int b, void *c, int d, void (*e)(void *), void *f, int g);
extern unsigned int CARDi_ReadRomIDCore(void);
extern void CARDi_ReadRomSyncCore(CardService *unused);
extern int CARDi_Request(CardService *service, int command, int count);
extern void CARDi_RequestStreamCommandCore(CardService *service);
extern void CARDi_SetCardDma(void);
extern void CARDi_SetRomOp(unsigned int cmd, unsigned int arg);
extern void CARDi_SetTask(void (*task)(CardService *service));
extern int CARDi_TryReadCardDma(CardRomReader *out);
extern int CARDi_WaitAsync(void);

#endif /* GAME_CARD_SERVICE_H_ */
