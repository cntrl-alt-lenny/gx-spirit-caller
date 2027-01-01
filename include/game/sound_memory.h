#ifndef GAME_SOUND_MEMORY_H_
#define GAME_SOUND_MEMORY_H_

/* The first word follows the load requests. The stack pointer also has its own label. */
typedef struct {
    int unk0;
    char *stack;
} SoundStreamWork;

extern SoundStreamWork gSoundStreamWork;
extern unsigned short gSoundLoadState_IsBusy;
extern char *gSoundStreamStack;    /* the stack of the stream thread */
extern int gSoundArchiveRomOffset;
extern unsigned short gSound_Flags;    /* gSound.flags; 4: the thread is to end */
extern void (*gSound_LoadThreadSleepCallback)(void *);    /* called before the thread sleeps */
extern void *gSound_LoadIdleCallbackArg;    /* its argument */
extern unsigned short gSoundAdpcmDiffTable[8][89];    /* step per code and step index */
extern char gSoundDirectory[8];

#define SOUND_WORK_MEMORY_SIZE 0x80000
extern char gSoundWorkMemory[SOUND_WORK_MEMORY_SIZE];

#endif /* GAME_SOUND_MEMORY_H_ */
