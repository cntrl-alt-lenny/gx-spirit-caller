#ifndef GAME_SOUND_ENTRY_H_
#define GAME_SOUND_ENTRY_H_

#include "sound_handle.h"
#include "sound_ramp.h"

/* Identifiers and definitions of sounds, and the sounds that play, for sound.h and sound_state.h. */

struct SoundArcBlock;
struct SoundBankWork;
struct SoundStreamPlayer;

/* The low 16 bits of an identifier are the index of the SoundDef. */
#define SOUND_ID_EFFECT 0x1000000
#define SOUND_ID_MARKED 0x2000000           /* an effect with SOUND_DEF_MARKED */
#define SOUND_ID_FULL 0x8000000             /* made by Sound_NormaliseSoundId: the kind is in bits 20-23 */
#define SOUND_ID_KIND(id) (((id) >> 20) & 15)

enum {
    SOUND_KIND_SEQUENCE = 1,
    SOUND_KIND_SEQUENCE_ARCHIVE = 2,
    SOUND_KIND_SEQUENCE_ARCHIVE_3 = 3,      /* may displace others to get its data loaded */
    SOUND_KIND_STREAM = 4,
    SOUND_KIND_WAVE = 5,
    SOUND_KIND_BANK_WORK = 6,               /* only of a block: a SoundBankWork */
    SOUND_KIND_BANK = 8,                    /* this and GROUP are only loaded, not played */
    SOUND_KIND_GROUP = 10,
    SOUND_KIND_VOW = 12,                    /* only of a block: the vow data of a sound */
    SOUND_KIND_ARCHIVE_WAVE = 13            /* only of a block: one wave of a wave archive */
};

/* One sound of the game's own ds_data_hed.sdat. */
typedef struct {
    unsigned char priority;                 /* bits 0-6 */
    unsigned char kind;                     /* low half: SOUND_KIND_...; high half: ducking */
    unsigned short number;                  /* 0x02: in the sound archive, by kind */
    unsigned short bankNo;
    unsigned char param;                    /* 0x06: index in a sequence archive, among others */
    unsigned char flags;                    /* 0x07: SOUND_DEF_...; low half: hold frames / 2 */
    unsigned char limit;                    /* 0x08: low half: copies at once, less 1 */
    unsigned char variations;               /* 0x09: top 3 bits: neighbours to pick from */
    unsigned char group;                    /* 0x0a: low 5 bits: exclusive group, 0: none */
    unsigned char unk0b;
} SoundDef;                                 /* 0xc bytes */

#define SOUND_DEF_KEPT 0x10                 /* left alone by SOUND_ALL_UNKEPT_EFFECTS fades */
#define SOUND_DEF_ADPCM 0x20                /* a stream that needs a buffer for ADPCM blocks */
#define SOUND_DEF_STEREO 0x40               /* two channels: a stream gets two, Sound_SetPan pans
                                             * two tracks apart */
#define SOUND_DEF_MARKED 0x80

typedef struct SoundLoadRequest {
    int unk0;
    union { unsigned int soundId; int id; };           /* 0x04: 0: free */
    unsigned int loadFlags;         /* 0x08: SOUND_LOAD_... */
    int unkc;
    struct SoundBankWork *bankWork;        /* 0x10 */
    unsigned int fileIds[8];        /* 0x14: 0xffff ends the list */
    struct SoundArcBlock *blocks[8];       /* 0x34 */
    unsigned short droppedMask;     /* 0x54: blocks given up, to be read again */
    signed char retries;            /* 0x56: left; Sound_UpdatePlayback counts it down */
    unsigned char steps;            /* 0x57: SOUND_BANK_... */
    unsigned char state;            /* 0x58: SOUND_REQUEST_... */
    signed char refCount;           /* 0x59 */
    unsigned char isKept;           /* 0x5a: Sound_UnloadData */
    unsigned char pad5b;
} SoundLoadRequest;                 /* 0x5c bytes */

/* SoundLoadRequest.state */
enum {
    SOUND_REQUEST_READY = 1,
    SOUND_REQUEST_READING = 2,
    SOUND_REQUEST_BANK = 3,         /* sets up the bank's waves */
    SOUND_REQUEST_FAILED = 4
};

/* SoundLoadRequest.loadFlags, which are the options the sound was started with */
enum {
    SOUND_LOAD_UNK_80 = 0x80,           /* given with NOW; a resume then does not reload the waves */
    SOUND_LOAD_PRIORITY_LOW = 0x200,    /* with PRIORITY: 1 instead of 2 */
    SOUND_LOAD_PRIORITY = 0x400,
    SOUND_LOAD_IF_SPACE = 0x1000,       /* asks for the largest free space, not the total */
    SOUND_LOAD_NOW = 0x8000             /* the caller reads new blocks, not the load thread */
};

typedef struct { int x, y; } SoundPosition;
typedef struct SoundEntry SoundEntry;
struct SoundEntry {
    SoundLoadRequest *load;
    union {                                 /* 0x04 */
        void *handle;
        struct SoundStreamPlayer *stream;
        SndHandle sequence;
    };
    unsigned char *vowData;                 /* 0x08: timed values 0-7, mouth shapes (guess) */
    SoundRamp pitchRamp;                    /* 0x0c */
    short pitch;                            /* 0x18 */
    unsigned short speed;                   /* 0x1a (guess) */
    unsigned short fadeFrames;              /* 0x1c: to fade in */
    unsigned short vowPos;                  /* 0x1e */
    signed char vowElapsed;                 /* 0x20 */
    unsigned char vowValue;                 /* 0x21 */
    short linkedMusic;                      /* 0x22: started with it, -1: none */
    signed char pan;                        /* 0x24: 0 to 127, SOUND_PAN_CENTRE is the middle */
    signed char appliedPan;
    signed char volume;                     /* 0x26 */
    unsigned char volumeScale;  /* 127 leaves the entry volume unchanged */
    unsigned char pauseVolume;              /* 0x28 */
    unsigned char trackParam26;
    unsigned char trackParam25;
    signed char holdFrames;                 /* 0x2b: not restarted until these have passed */
    unsigned char unk2c;
    unsigned char pauseTimer;               /* 0x2d */
    unsigned char pauseFrames;              /* 0x2e */
    unsigned char resumeFrames;             /* 0x2f */
    unsigned char unk30[4];
    unsigned int id;                        /* 0x34 */
    int streamPosition;                     /* 0x38: kept while paused */
    int options;                            /* 0x3c: the flags it was started with */
    SoundRamp waveVolume;                   /* 0x40 */
    union {
        struct { int x, y; };
        SoundPosition position;         /* 0x4c */
        SoundPosition *source;          /* SOUND_SPATIAL_POINTER */
    };
    unsigned char pad54[4];
    unsigned short spatial;                 /* 0x58: SOUND_SPATIAL_... */
    unsigned short unk5a;
    SoundEntry *link;                       /* 0x5c: its partner (SOUND_HAS_LINK, SOUND_IS_LINK) */
    short *watchedValue;                    /* 0x60: for Sound_SpeedUpAsValueFalls */
    short watchedLimit;
    short watchedStage;
    unsigned short flags;                   /* 0x68: SOUND_PAUSED and the rest */
    signed char number;                     /* 0x6a: its index in gSoundEntries, -1: free */
    unsigned char unk6b;
    unsigned char channel;                  /* 0x6c: music entry or stream number */
    signed char slot;                       /* 0x6d: the caller's choice, -1: none */
    signed char sameOrder;                  /* 0x6e: age among those with the same id */
    signed char rangeOrder;                 /* 0x6f: age among those of its kind of entry */
    unsigned char pauseState;               /* 0x70 */
    unsigned char nextPauseState;
    unsigned char unk72;
    signed char isWatched;                /* 0x73: 1: Sound_SpeedUpAsValueFalls looks at it */
    unsigned short requestedIndex;          /* 0x74: before a variation was picked */
    unsigned short unk76;
};                                          /* 0x78 bytes */

/* SoundEntry.flags */
#define SOUND_PAUSED 0x1
#define SOUND_UNK_2 0x2
#define SOUND_PAUSING 0x4                   /* the pause or resume steps are running */
#define SOUND_RESUME_REQUEST 0x8
#define SOUND_PAUSE_REQUEST 0x10
#define SOUND_HAS_LINK 0x100
#define SOUND_IS_LINK 0x200
#define SOUND_STOPPING 0x400                /* stops when the fade ends */
#define SOUND_UNK_800 0x800                 /* an update does not start the sound */
#define SOUND_SUSPENDED 0x1000              /* music set aside, to be resumed */
#define SOUND_WAITING 0x2000                /* music entered but not loaded yet */
#define SOUND_STARTING 0x4000               /* an update is still to start it */

/* SoundEntry.pauseState: the steps of Sound_UpdatePlaybackState */
enum {
    PAUSE_FADE_OUT = 1,
    PAUSE_STOP,
    PAUSE_HELD,                             /* until a resume is asked for */
    PAUSE_RELOAD,
    PAUSE_RESTART,
    PAUSE_FADE_IN,
    PAUSE_STEP_MASK = 15,
    PAUSE_STEP_ENTERED = 0x80
};

#define SOUND_VOLUME_MAX 127
#define SOUND_PAN_CENTRE 64

#endif
