/* game/sound_state.h: the game's sound layer over NNS_Snd (the Sound_ and Sound_ResetState to
 * DwcAp_CheckOtherSlotNamePrefix code).
 *
 * gSound holds the global state and gSoundEntries the 28 sounds that can play at once: 0 to 3 are
 * music, 4 to 19 effects and 20 to 27 streams. A sound is asked for by identifier; SoundDef, from
 * the game's own ds_data_hed.sdat, says what kind it is and how it may play. Its data stays in a
 * SoundLoadRequest.
 *
 * Names come from what this code does with them; "(guess)" marks what is likely but not shown. */
#ifndef GAME_SOUND_STATE_H_
#define GAME_SOUND_STATE_H_

/* ---- Identifiers ---- */

/* The low 16 bits are the index in SoundState.defs. */
#define SOUND_ID_EFFECT 0x1000000
#define SOUND_ID_MARKED 0x2000000           /* an effect with SOUND_DEF_MARKED */
#define SOUND_ID_FULL 0x8000000             /* made by Sound_NormaliseSoundId: the kind is in bits 20-23 */
#define SOUND_ID_KIND(id) (((id) >> 20) & 15)

/* Identifiers that stand for several sounds. */
#define SOUND_ALL_MUSIC 0x8f00000
#define SOUND_ALL_UNMARKED_EFFECTS 0x8f00001
#define SOUND_ALL_MARKED_EFFECTS 0x8f00002
#define SOUND_ALL_EFFECTS 0x8f00003
#define SOUND_ALL 0x8f00004
/* The same number means two groups. */
#define SOUND_ALL_UNKEPT_EFFECTS 0x8f00005          /* Sound_FadeOut: without SOUND_DEF_KEPT */
#define SOUND_VOLUME_DEF_MARKED_EFFECTS 0x8f00005   /* Sound_SetVolume: with SOUND_DEF_MARKED */

enum {
    SOUND_KIND_SEQUENCE = 1,
    SOUND_KIND_SEQUENCE_ARCHIVE = 2,
    SOUND_KIND_SEQUENCE_ARCHIVE_3 = 3,      /* may displace others to get its data loaded */
    SOUND_KIND_STREAM = 4,
    SOUND_KIND_WAVE = 5
};

enum {
    SOUND_MUSIC_ENTRIES = 4,
    SOUND_FIRST_STREAM_ENTRY = 20,
    SOUND_ENTRIES = 28
};

/* ---- Definitions of sounds ---- */

typedef struct {
    unsigned char priority;                 /* bits 0-6 */
    unsigned char kind;                     /* low half: SOUND_KIND_...; high half: ducking */
    unsigned short number;                  /* in the sound archive */
    unsigned char unk04[2];
    unsigned char param;                    /* 0x06: index in a sequence archive, among others */
    unsigned char flags;                    /* 0x07: SOUND_DEF_...; low half: hold frames / 2 */
    unsigned char limit;                    /* 0x08: low half: copies at once, less 1 */
    unsigned char variations;               /* 0x09: top 3 bits: neighbours to pick from */
    unsigned char group;                    /* 0x0a: low 5 bits: exclusive group, 0: none */
    unsigned char unk0b;
} SoundDef;                                 /* 0xc bytes */

#define SOUND_DEF_KEPT 0x10                 /* left alone by SOUND_ALL_UNKEPT_EFFECTS fades */
#define SOUND_DEF_SEPARATE_PAN 0x40         /* Sound_SetPan pans two tracks apart */
#define SOUND_DEF_MARKED 0x80

/* Head of ds_data_hed.sdat. */
typedef struct {
    unsigned int magic;                     /* 0x130 */
    unsigned int size;                      /* 0x04: of the block that follows this head */
    unsigned short musicCount;              /* 0x08 */
    unsigned short effectCount;             /* 0x0a */
    unsigned int tableOffset;               /* 0x0c */
    unsigned int tableSize;                 /* 0x10: the definitions follow the table */
} SoundArchiveHeader;                       /* 0x14 bytes */

/* ---- Loaded data and playing sounds ---- */

/* One of 32 (Sound_FindDataSlot). The record of game/sound.h, as far as this layer reads it. */
typedef struct SoundLoadRequest {
    int unk00;
    int id;                                 /* 0x04: 0: free */
    int loadFlags;                          /* 0x08: the options of the load; Sound_UnloadData
                                             * clears them */
    unsigned char pad0c[0x4a];
    signed char retries;                    /* 0x56: left; Sound_UpdatePlayback counts it down */
    unsigned char unk57;
    unsigned char state;                    /* 0x58: 1: ready, 4: failed */
    signed char refCount;                   /* 0x59 */
    unsigned char isKept;                   /* 0x5a: Sound_UnloadData leaves it without force */
} SoundLoadRequest;                         /* 0x5c bytes */

/* A value that moves to a target over some frames. */
typedef struct SoundRamp {
    int current;                            /* 8 bits of fraction */
    int target;
    short step;
    short frames;                           /* left */
} SoundRamp;                                /* 0xc bytes */

typedef struct SoundEntry SoundEntry;
struct SoundEntry {
    SoundLoadRequest *load;
    void *handle;                           /* 0x04: of the player, stream or wave */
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
    unsigned char unk27;
    unsigned char pauseVolume;              /* 0x28 */
    unsigned char unk29;
    unsigned char unk2a;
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
    int x, y;                               /* 0x4c: of the source; x alone may be a pointer */
    unsigned char pad54[4];
    unsigned short spatial;                 /* 0x58: SOUND_SPATIAL_... */
    unsigned short unk5a;
    SoundEntry *link;                       /* 0x5c: its partner (SOUND_HAS_LINK, SOUND_IS_LINK) */
    short *watchedValue;                    /* 0x60: for Sound_SpeedUpAsValueFalls */
    short watchedLimit;
    short watchedStage;
    unsigned short state;                   /* 0x68: SOUND_... below */
    signed char number;                     /* 0x6a: its index in gSoundEntries, -1: free */
    unsigned char unk6b;
    unsigned char channel;                  /* 0x6c: music entry or stream number */
    signed char slot;                       /* 0x6d: the caller's choice, -1: none */
    signed char sameOrder;                  /* 0x6e: age among those with the same id */
    signed char rangeOrder;                 /* 0x6f: age among those of its kind of entry */
    unsigned char pauseState;               /* 0x70 */
    unsigned char nextPauseState;
    unsigned char unk72;
    unsigned char isWatched;                /* 0x73: 1: Sound_SpeedUpAsValueFalls looks at it */
    unsigned short requestedIndex;          /* 0x74: before a variation was picked */
    unsigned short unk76;
};                                          /* 0x78 bytes */

/* SoundEntry.state */
#define SOUND_PAUSED 0x1
#define SOUND_UNK_2 0x2
#define SOUND_HAS_LINK 0x100
#define SOUND_IS_LINK 0x200
#define SOUND_STOPPING 0x400                /* stops when the fade ends */
#define SOUND_SUSPENDED 0x1000              /* music set aside, to be resumed */
#define SOUND_WAITING 0x2000                /* music entered but not loaded yet */
#define SOUND_STARTING 0x4000               /* an update is still to start it */

/* SoundEntry.spatial */
#define SOUND_SPATIAL_FIXED_VOLUME 0x1
#define SOUND_SPATIAL_FIXED_PAN 0x2
#define SOUND_SPATIAL_RELATIVE 0x4          /* the position is already relative to the listener */
#define SOUND_SPATIAL_POINTER 0x8           /* x is a pointer to the position */
#define SOUND_SPATIAL_FOLLOW_VOLUME 0x10    /* else the volume is set the first time only */
#define SOUND_SPATIAL_FOLLOW_PAN 0x20
#define SOUND_SPATIAL_PLACED 0x40           /* set the first time */

/* ---- The global state ---- */

typedef struct {
    unsigned short effectCount;
    short unk02;
    short currentMusic;                     /* 0x04: index in gSound_MusicEntries, -1: none */
    unsigned short pendingFrames;           /* 0x06: since the last update */
    short duckCount;                        /* 0x08: sounds that hold the music down */
    unsigned short musicCount;              /* 0x0a: the first effect index */
    unsigned short playResult;              /* 0x0c: of Sound_SelectOrCreateMusicEntry: 1, 2, 0x80 or 0 */
    short unk0e;
    short unk10;                            /* 0x10: not below 0: no capture effect (guess) */
    unsigned short flags;                   /* 0x12: SOUND_STATE_... */
    unsigned short effectEnd;               /* 0x14 */
    unsigned short unk16;
    char *loadStack;                        /* 0x18: the start of the caller's memory */
    SoundArchiveHeader *header;             /* 0x1c */
    int unk20, unk24;
    unsigned int vowTableSize;              /* 0x28 */
    int unk2c;
    void *soundHeap;                        /* 0x30: from NNS_SndHeapCreate */
    SoundDef *defs;                         /* 0x34 */
    void *romDmaChannel;                    /* 0x38 */
    char *table;                            /* 0x3c: between the header and the definitions */
    unsigned int heapSize;                  /* 0x40: of `heap` */
    unsigned int memorySize;                /* 0x44: of the caller's memory */
    int unk48;
    char *vowTable;                         /* 0x4c: ds_data_vow.sdat, or null */
    void *heap;                             /* 0x50: from NNS_FndCreateExpHeapEx */
    int frameCount;                         /* 0x54 */
    char *captureBuffer;                    /* 0x58: 0x3000 bytes, or null */
    volatile unsigned int seedLow;          /* 0x5c */
    volatile unsigned int seedHigh;
} SoundState;                               /* 0x64 bytes */

/* SoundState.flags */
#define SOUND_STATE_LOAD_THREAD 0x2
#define SOUND_STATE_UNK_8 0x8
#define SOUND_STATE_UNK_1000 0x1000         /* adds 0x8080 to the options of new sounds */
#define SOUND_STATE_SHUTTING_DOWN 0x2000
#define SOUND_STATE_ENABLED 0x4000
#define SOUND_STATE_RUNNING 0x8000

/* data_020fe480 */
typedef struct {
    short effect;                           /* the capture effect in use, or negative */
    short pad02;
    int priority;                           /* 0x04: the one given to Sound_InitArchiveAndHeap */
} SoundCaptureSettings;                     /* 8 bytes */

/* The point the positions of sounds are heard from. */
typedef struct {
    int x, y;
    unsigned char pad08[8];
    unsigned short nearDistance;            /* 0x10: full volume up to here */
    unsigned short farDistance;             /* 0x12: farVolume from here on */
    unsigned char pad14[6];
    unsigned char farVolume;                /* 0x1a */
    unsigned char flags;                    /* 0x1b: 0x80: positions are followed */
} SoundListener;                            /* 0x1c bytes */

/* Sound_SelectOrCreateMusicEntry matches only if it sees gSound as this short: the first 0x14 bytes of
 * SoundState, with the same names. */
typedef struct {
    unsigned short effectCount;
    short unk02;
    short currentMusic;
    unsigned short pendingFrames;
    short duckCount;
    unsigned short musicCount;
    unsigned short playResult;
    short unk0e;
    short unk10;
    unsigned short flags;
} SoundStateHead;

#ifdef SOUND_STATE_HEAD_ONLY
extern SoundStateHead gSound;
#else
extern SoundState gSound;
#endif
extern SoundCaptureSettings data_020fe480;
extern SoundEntry gSoundEntries[SOUND_ENTRIES];
extern SoundEntry *gSound_MusicEntries[];        /* the music of each of the SOUND_MUSIC_ENTRIES */

extern int Sound_InitArchiveAndHeap(char *path, char *memory, int size, int priority,
                                    int loadPriority);
extern void Sound_Shutdown(void);
extern int Sound_FadeOut(unsigned int id, int frames);
extern int Sound_SetVolume(int id, int volume, unsigned short frames);
extern void Sound_SetEntryVolume(SoundEntry *entry, int volume, unsigned short frames);
extern void Sound_StopLinkedEntries(SoundEntry *entry, int frames);     /* and its link */
extern void Sound_UpdateSpatialSound(SoundEntry *entry);

/* The playing sound of an identifier, or the entry at an address, playing or not; else null. */
extern SoundEntry *Sound_FindEntry(int id);
/* Full identifier from an index, an identifier or the address of an entry; 0 if a bad address. */
extern unsigned int Sound_NormaliseSoundId(unsigned int id);
/* May this identifier take that entry over, by priority? */
extern int Sound_CanReplaceEntry(int id, int number);
/* Stops a sound of the same priority or lower to free loaded data; 0 if there is none. */
extern int Sound_StopEffectsAtOrBelowPriority(unsigned int id, SoundEntry *exclude);
/* The number of the entry to use, or -1. */
extern int Sound_ChooseEntryIndex(unsigned int id, int index, int slot, unsigned int limit, int isEffect);
/* Takes the entry out of the two age orders and puts it back as the newest, or leaves it out. */
extern void Sound_UpdateEntryOrder(SoundEntry *entry, int remove);
/* Loads a sound into an entry; returns the entry or null. */
extern SoundEntry *Sound_PreparePlaybackEntry(int id, int slot, int fadeFrames, int options);
/* Starts music on a channel; returns its entry or null. */
extern SoundEntry *Sound_SelectOrCreateMusicEntry(int id, int options, int fadeInFrames, int fadeOutFrames,
                                 int mode);
/* Drops one reference to the loaded data of one sound, or of each if `id` is negative. */
extern int Sound_UnloadData(int id, int force);
extern void Sound_StopReverb(int frames);              /* ends the reverb */
extern int Sound_SetCaptureEffect(int effect);               /* starts a capture effect */
extern SoundEntry *Sound_GetCurrentMusicEntry(void);             /* of the current music, or null */

#endif /* GAME_SOUND_STATE_H_ */
