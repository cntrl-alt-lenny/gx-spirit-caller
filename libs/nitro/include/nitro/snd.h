/* nitro/snd.h: the command queue of the sound library.
 *
 * From our own matched code. Plain C types, because our files define u32 in two ways. `void *` is an
 * object whose type our files do not share yet. */
#ifndef NITRO_SND_H_
#define NITRO_SND_H_

#ifdef __cplusplus
extern "C" {
#endif

typedef struct SndCommand {
    struct SndCommand *next;
    int command;
    union {
        int args[4];
        void *sharedWork;       /* command 0x1d */
    };
} SndCommand;                   /* 0x18 bytes */

void PushCommand_impl(int command, int a, int b, int c, int d);
/* Bit 0 of flags: wait until there is room. Bit 1: tell the other CPU at once. */
int SND_FlushCommand(int flags);
int SND_GetCurrentCommandTag(void);
void SND_WaitForCommandProc(int tag);

#ifdef __cplusplus
}
#endif

#endif
