#ifndef GAME_SOUND_ENTRY_H_
#define GAME_SOUND_ENTRY_H_

#include "sound_handle.h"
#include "sound_ramp.h"

struct SoundArcBlock;
struct SoundBankWork;
struct SoundStreamPlayer;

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
    signed char pan;                        /* 0x24: 0x40 is the middle */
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
    union { unsigned short state, flags; }; /* 0x68 */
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

#endif
