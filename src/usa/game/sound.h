/* game/sound.h: the sound system of the main program.
 *
 * A playing sound is one SoundEntry. Its data is read from the sound archive into SoundArcBlocks
 * of an expanded heap, gathered per sound in a SoundLoadRequest and read by the load thread.
 * Streams play through eight SoundStreamPlayers.
 *
 * Names come from this game's code; "(guess)" marks what is likely but not shown.
 * Plain C types, because our files define u32 in two ways. */
#ifndef GAME_SOUND_H_
#define GAME_SOUND_H_

/* ---- Sound numbers ---- */

/* A built sound number: the index in SoundDef, the kind in bits 20 to 23, and these bits. */
#define SOUND_ID_EFFECT       0x1000000
#define SOUND_ID_EFFECT_MARKED 0x2000000    /* an effect whose SoundDef has attr bit 0x80 */
#define SOUND_ID_BUILT        0x8000000
#define SOUND_ID_KIND(id)     (((id) >> 20) & 0xf)
enum {
    SOUND_KIND_SEQ = 1,
    SOUND_KIND_SEQARC = 3,
    SOUND_KIND_STREAM = 4,
    SOUND_KIND_WAVE_OUT = 5,
    SOUND_KIND_BANK = 8,
    SOUND_KIND_GROUP = 10
};

/* Numbers that mean several entries at once (Sound_RequestPauseOrResume). */
enum {
    SOUND_ALL_BUT_EFFECTS = 0x8f00000,
    SOUND_ALL_UNMARKED_EFFECTS = 0x8f00001,
    SOUND_ALL_MARKED_EFFECTS = 0x8f00002,
    SOUND_ALL_EFFECTS = 0x8f00003,
    SOUND_ALL = 0x8f00004
};

/* One sound of the game's own table (gSoundDefs). */
typedef struct {
    unsigned char unk0;
    unsigned char kind;             /* 0x1: low 4 bits SOUND_KIND_... */
    unsigned short arcNo;           /* 0x2: number in the archive, by kind */
    unsigned short bankNo;          /* 0x4 */
    unsigned char param;
    unsigned char attr;             /* 0x7 */
    unsigned char unk8[4];
} SoundDef;                         /* 0xc bytes */

/* ---- Ramps: values that move to a target, one step each update ---- */

typedef struct SoundRamp {
    int current;                    /* 8 fraction bits */
    int target;
    short step;
    short frames;                   /* left */
} SoundRamp;                        /* 0xc bytes */

typedef struct SoundShortRamp {
    short current;                  /* 8 fraction bits */
    short target;
    short step;
    short frames;                   /* left */
} SoundShortRamp;

/* The track volumes of one of the first four entries (gSoundTrackFades). */
typedef struct {
    unsigned short activeMask;      /* one bit per track that is ramping */
    unsigned short unk2;
    SoundShortRamp track[16];
} SoundTrackRamps;                  /* 0x84 bytes */

/* ---- The playing sounds (gSoundEntries) ---- */

typedef struct SoundEntry {
    struct SoundLoadRequest *request;   /* 0x00 */
    void *handle;                   /* 0x04: the library's handle, or a SoundStreamPlayer */
    unsigned char unk08[0x26];
    unsigned char pauseFrames;      /* 0x2e: fade to the pause */
    unsigned char resumeFrames;     /* 0x2f: fade back */
    unsigned char unk30;
    unsigned char unk31[3];
    unsigned int id;                /* 0x34 */
    unsigned char unk38[0x30];
    unsigned short flags;           /* 0x68: SOUND_ENTRY_... */
    signed char number;             /* 0x6a: its index in gSoundEntries, below 0: free */
    unsigned char unk6b;
    unsigned char channel;          /* 0x6c: of a stream, the number of its player */
    unsigned char unk6d[7];
    unsigned short alias;           /* 0x74 */
    unsigned char unk76[2];
} SoundEntry;                       /* 0x78 bytes */

#define SOUND_ENTRY_COUNT 28

enum {
    SOUND_ENTRY_PAUSED = 0x1,
    SOUND_ENTRY_PAUSING = 0x4,          /* the pause or resume steps are running */
    SOUND_ENTRY_RESUME_REQUEST = 0x8,
    SOUND_ENTRY_PAUSE_REQUEST = 0x10,
    SOUND_ENTRY_STOPPING = 0x400,
    SOUND_ENTRY_NOT_STARTED = 0x4000
};

#define SOUND_PAUSE 0x1             /* mode of Sound_SetEntryPause: without it, resume */

/* The start of gSound; only what the files with this header use. */
typedef struct {
    unsigned char unk00[0x12];
    unsigned short flags;           /* 0x12: SOUND_SYSTEM_... */
    unsigned char unk14[0x38];
    int *sizeTable;                 /* 0x4c: see Sound_GetTableValueOrAccumulatedOffset */
} SoundSystem;

#define SOUND_SYSTEM_ENABLED 0x4000 /* (guess) requests are accepted */

/* ---- The archive's information records ---- */

typedef struct {
    unsigned int fileId;
    unsigned short bankNo;
} SoundSeqInfo;

typedef struct {
    unsigned int fileId;
} SoundSeqArcInfo;

typedef struct {
    unsigned int fileId;
    unsigned short waveArcNo[4];    /* 0xffff: none */
} SoundBankInfo;

typedef struct {
    unsigned int fileId : 24;
    unsigned int flags : 8;         /* bit 0: the waves are loaded one by one */
} SoundWaveArcInfo;

typedef struct {
    unsigned int fileId;
    unsigned char unk4;
} SoundStrmInfo;

typedef struct {
    unsigned char type;             /* SOUND_GROUP_... */
    unsigned char pad1[3];
    int number;
} SoundGroupItem;

typedef struct {
    unsigned int count;
    SoundGroupItem items[1];
} SoundGroupInfo;

enum { SOUND_GROUP_SEQ, SOUND_GROUP_BANK, SOUND_GROUP_WAVEARC, SOUND_GROUP_SEQARC };

/* Per wave archive (gSoundWaveArcEntries). */
typedef struct {
    unsigned short fileId;
    short waveCount;
} SoundWaveArcEntry;

/* ---- Blocks read from the archive ---- */

/* Head of a block of the sound heap; the data follows. All of them are in the list
 * gSoundArchiveBlocks. */
typedef struct SoundArcBlock {
    void *prev;                     /* 0x00: the list link */
    void *next;
    struct SoundReadSlot *slot;     /* 0x08: while it is being read */
    int size;                       /* 0x0c: bytes of data; a SoundBankWork: with this head */
    int remaining;                  /* 0x10: still to read */
    unsigned int id;                /* 0x14: file number, or a number with SOUND_ID_BUILT */
    int fileOffset;                 /* 0x18: of a part of a file */
    unsigned char refs;             /* 0x1c */
    signed char state;              /* 0x1d: SOUND_BLOCK_... */
    unsigned char type;             /* 0x1e: SOUND_BLOCK_TYPE_... */
    unsigned char priority;         /* 0x1f: 0 to 2 */
} SoundArcBlock;                    /* 0x20 bytes */

#define SOUND_BLOCK_HEADER_SIZE 0x20
#define SOUND_BLOCK_DATA(block) ((char *)(block) + SOUND_BLOCK_HEADER_SIZE)

enum {
    SOUND_BLOCK_FAILED = -1,
    SOUND_BLOCK_READY = 1,
    SOUND_BLOCK_QUEUED = 2,
    SOUND_BLOCK_READING = 3,        /* has a read slot */
    SOUND_BLOCK_WAITING = 4         /* for a read slot */
};
enum {
    SOUND_BLOCK_TYPE_SEQ,
    SOUND_BLOCK_TYPE_BANK,
    SOUND_BLOCK_TYPE_WAVEARC,
    SOUND_BLOCK_TYPE_SEQARC,
    SOUND_BLOCK_TYPE_SMALL,         /* a stream's header, or a SoundBankWork */
    SOUND_BLOCK_TYPE_WAVE = 6,      /* one wave of an archive */
    SOUND_BLOCK_TYPE_WAVEARC_HEAD = 7   /* a wave archive without its waves */
};

/* The block that lists the single waves a bank needs. */
typedef struct {
    SoundArcBlock block;
    int unk20;
    int freeSize;                   /* 0x24: room for waves, less those listed */
    unsigned short bankNo;          /* 0x28 */
    unsigned short bankFileId;
    unsigned short waveArcNo;       /* 0x2c */
    unsigned short waveArcFileId;
    short waveCount;                /* 0x30 */
    unsigned short unk32;
    SoundArcBlock *waves[1];        /* 0x34: waveCount of them */
} SoundBankWork;

/* One of six reads in progress (gSoundReadSlots), two for each priority. */
typedef struct SoundReadSlot {
    int romBase;                    /* of the sound archive */
    SoundArcBlock *owner;           /* 0: free */
    short state;                    /* 1: read on, 0: done, -1: failed */
    unsigned short priority;
} SoundReadSlot;                    /* 0xc bytes */

#define SOUND_READ_SLOT_COUNT 6

/* ---- Loading a sound ---- */

/* The blocks one sound needs (gSoundLoadRequests). gSoundLoadRequests_Last names the last of them. */
typedef struct SoundLoadRequest {
    int unk0;
    unsigned int soundId;           /* 0x04: 0: free */
    unsigned int loadFlags;         /* 0x08: SOUND_LOAD_... */
    int unkc;
    SoundBankWork *bankWork;        /* 0x10 */
    unsigned int fileIds[8];        /* 0x14: 0xffff ends the list */
    SoundArcBlock *blocks[8];       /* 0x34 */
    unsigned short droppedMask;     /* 0x54: blocks given up, to be read again */
    signed char retries;            /* 0x56: left; Sound_UpdatePlayback counts it down */
    unsigned char steps;            /* 0x57: SOUND_BANK_... */
    unsigned char state;            /* 0x58: SOUND_REQUEST_... */
    signed char refCount;           /* 0x59 */
    unsigned char unk5a;
    unsigned char pad5b;
} SoundLoadRequest;                 /* 0x5c bytes */

#define SOUND_LOAD_REQUEST_COUNT 32

enum {
    SOUND_REQUEST_READY = 1,
    SOUND_REQUEST_READING = 2,
    SOUND_REQUEST_BANK = 3,         /* sets up the bank's waves */
    SOUND_REQUEST_FAILED = 4
};
enum {                              /* steps of Sound_LoadInstrumentWaves that are done */
    SOUND_BANK_DONE = 0x10,         /* set together with LINKED (guess) */
    SOUND_BANK_LINKED = 0x20,
    SOUND_BANK_WAVES_LISTED = 0x40,
    SOUND_BANK_TABLE_MOVED = 0x80
};
enum {
    SOUND_LOAD_PRIORITY_LOW = 0x200,    /* with PRIORITY: 1 instead of 2 */
    SOUND_LOAD_PRIORITY = 0x400,
    SOUND_LOAD_IF_SPACE = 0x1000,       /* asks for the largest free space, not the total */
    SOUND_LOAD_NOW = 0x8000             /* the caller reads new blocks, not the load thread */
};

/* gSoundLoadState */
typedef struct {
    volatile unsigned short requestFlags;   /* 0x81 when a block is queued */
    unsigned short isBusy;          /* 0x2: the load thread has more blocks to read */
    unsigned short isDirect;        /* 0x4: no load thread work; the archive's addresses are used */
    short soundId;                  /* 0x6: (guess) low half of the sound being loaded */
    int romBase;                    /* 0x8: gSoundArchiveRomOffset */
    SoundArcBlock **blockCursor;    /* 0xc: next free place in the request */
    unsigned int *idCursor;         /* 0x10 */
} SoundLoadState;

/* ---- Streams ---- */

/* The start of a stream file, as read into a block. */
typedef struct {
    unsigned char unk00[0x18];
    unsigned char waveType;         /* 0x18 */
    unsigned char unk19;
    unsigned char channelCount;     /* 0x1a */
    unsigned char unk1b;
    unsigned short sampleRate;      /* 0x1c */
    unsigned short timer;           /* 0x1e: (guess) */
    int loopStart;                  /* 0x20 */
    int sampleCount;                /* 0x24 */
    int dataOffset;                 /* 0x28: in the file */
    int blockCount;                 /* 0x2c */
    int blockBytes;                 /* 0x30: per channel */
    int blockSamples;               /* 0x34 */
    int lastBlockBytes;             /* 0x38 */
    int lastBlockSamples;           /* 0x3c */
} SoundStreamHeader;                /* 0x40 bytes */

#define SOUND_STREAM_HEADER_SIZE 0x40

/* A place in a stream. A player's state memory starts with two of them. */
typedef struct SoundStreamCursor {
    unsigned int pos;
    short blockCount;              /* 0x4 */
    unsigned short filled;          /* 0x6: samples in the buffer so far, with unkbf set */
    unsigned char unk08[3];
    unsigned char unk0b;
    unsigned int pos0;              /* 0x0c: per channel */
    unsigned short filled0;         /* 0x10: the same without unkbf, per channel */
    unsigned short block0;          /* 0x12: 0xffff: none (guess) */
    unsigned char unk14[3];
    unsigned char unk17;
    unsigned int pos1;              /* 0x18 */
    unsigned short filled1;         /* 0x1c */
    unsigned short block1;          /* 0x1e */
} SoundStreamCursor;                /* 0x20 bytes */

typedef struct SoundStreamPlayer {
    struct SoundStreamPlayer **owner;   /* 0x00: the variable that holds this player */
    unsigned char strm[0x5c];       /* 0x04: the library's stream */
    int unk60;
    int unk64;
    unsigned int pos;               /* 0x68: start in ms, then the archive offset of the file */
    int channelOffset;              /* 0x6c: from the first channel's data to the second's */
    unsigned int end;               /* 0x70: in samples */
    SoundStreamHeader *header;      /* 0x74 */
    SoundStreamCursor *cursors;     /* 0x78: 0xe0 bytes of state */
    void *waveBuffer;               /* 0x7c: 0x800 bytes per channel */
    char *ringBuffer;               /* 0x80: 0x1000 bytes per channel */
    void *extraBuffer;              /* 0x84: only for some sounds */
    SoundRamp fade;                 /* 0x88: Sound_StopStream fades it to 0 */
    SoundRamp volume;               /* 0x94 */
    SoundRamp pan;                  /* 0xa0 */
    unsigned short strmNo;          /* 0xac */
    unsigned char hwChannel[2];     /* 0xae: 0xff: none */
    unsigned short flags;           /* 0xb0: SOUND_STREAM_... */
    unsigned short blockSamples;    /* 0xb2 */
    unsigned short unkb4;
    unsigned short blockStep;       /* 0xb6: how far one block moves the position */
    unsigned short channelCount;    /* 0xb8 */
    short queuedCount;              /* 0xba: nodes waiting in gSoundStreamPendingRequests */
    unsigned char playerNo;         /* 0xbc */
    unsigned char unkbd;
    unsigned char sampleBytes;      /* 0xbe: Sound_ReadStreamPcm */
    unsigned char unkbf;
    signed char endCountdown;       /* 0xc0 */
    unsigned char isReady;          /* 0xc1 */
    unsigned char unkc2;
    unsigned char padc3;
} SoundStreamPlayer;                /* 0xc4 bytes */

#define SOUND_STREAM_PLAYER_COUNT 8
#define SOUND_HW_CHANNEL_COUNT 16

enum {
    SOUND_STREAM_STOPPED = 0x1,
    SOUND_STREAM_NO_LOOP = 0x2,         /* (guess) */
    SOUND_STREAM_END_REACHED = 0x4,
    SOUND_STREAM_COPY_PENDING = 0x10,   /* for func_0203b664 */
    SOUND_STREAM_FADE_STOP = 0x1000,
    SOUND_STREAM_NOT_STARTED = 0x2000,  /* no hardware channels yet */
    SOUND_STREAM_PREPARED = 0x4000,     /* three blocks of silence were given out */
    SOUND_STREAM_IN_USE = 0x8000
};

/* A callback's work for the stream thread: 24 of them, free ones in gSoundFreeStreamRequests,
 * queued ones in gSoundStreamPendingRequests. */
typedef struct {
    void *prev;
    void *next;
    SoundStreamPlayer *player;      /* 0x08 */
    void *dest[2];                  /* 0x0c: per channel */
    unsigned int size;              /* 0x14 */
} SoundStreamNode;                  /* 0x18 bytes */

/* ---- Data ---- */

extern SoundEntry gSoundEntries[SOUND_ENTRY_COUNT];
extern SoundSystem gSound;
extern SoundTrackRamps gSoundTrackFades[];
extern SoundWaveArcEntry *gSoundWaveArcEntries;
extern SoundDef *gSoundDefs;
extern unsigned short *gSoundBankFreeSizesIn32ByteUnits;       /* per bank: room for its waves, in 32 bytes */
extern int gSoundLoaderMutexWanted;                   /* a caller waits: the load thread lets go */
extern void *data_0219b250;                 /* the heap of the blocks */
extern SoundLoadState gSoundLoadState;
extern char gSoundArchiveBlocks[0xc];       /* the list of blocks */
extern short gSoundCurrentBlockSlot[2];              /* [0]: the block cursor's index in the request */
extern SoundLoadRequest gSoundLoadRequests[];
extern SoundLoadRequest gSoundLoadRequests_Last[];    /* the last request */
extern char gSoundStreamPendingRequests[0xc];             /* the list of queued stream nodes */
extern char gSoundFreeStreamRequests[0xc];             /* the list of free ones */
extern SoundStreamPlayer gSoundStreamPlayers[];

/* ---- Functions ---- */

SoundEntry *Sound_FindEntry(int id);
int Sound_SetEntryPause(SoundEntry *entry, int mode, int pauseFrames, int unk30, int resumeFrames);

SoundArcBlock *Sound_FindArchiveBlock(int id);
void *Sound_AllocateArchiveBlock(void *heap, int size, int alignment);
void Sound_FreeArchiveBlock(SoundArcBlock *block, int unregister);
int Sound_ReadArchiveFile(int *romBase, unsigned int id, char *dst, int size, int offset, int fileOffset);
SoundArcBlock *Sound_AcquireWave(void *waveArc, int waveArcNo, unsigned int waveNo, int flags);
void *Sound_PrepareBankWaveData(SoundLoadRequest *request, int bankNo, int waveArcNo, int flags);
void *Sound_LoadArchiveFile(int fileId, int type, int flags);
int Sound_LoadStreamHeader(SoundStreamPlayer *player, int soundNo, int flags);
void Sound_AddBlockReference(SoundArcBlock *block);
void Sound_ReleaseArchiveBlock(SoundArcBlock *block);
void Sound_ReleaseArchiveRef(SoundLoadRequest *request);
void Sound_ReleaseArchiveBlocks(SoundLoadRequest *request);
void Sound_SelectBlockSlot(SoundLoadRequest *request, int index, int soundId);
SoundLoadRequest *Sound_AcquireDataSlot(int soundId, int unused);
int Sound_LoadInstrumentWaves(SoundLoadRequest *request, int flags);
SoundLoadRequest *Sound_PrepareSoundResources(int soundNo, int flags, int player);
int Sound_LoadBankWaveArchives(SoundLoadRequest *request, int bankNo, int flags);
int Sound_LoadBank(SoundLoadRequest *request, int bankNo, int flags);
int Sound_LoadSequence(SoundLoadRequest *request, int seqNo, int flags);
int Sound_LoadSequenceArchive(SoundLoadRequest *request, int seqArcNo, int flags);

void Sound_ResetStreamBlockFill(SoundStreamCursor *cursor);
void func_0203b664(SoundStreamPlayer *player, SoundStreamCursor *source);
int Sound_FillStreamBuffer(SoundStreamPlayer *player, void **dest, int index);

#endif /* GAME_SOUND_H_ */
