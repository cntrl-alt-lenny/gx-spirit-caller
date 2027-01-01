/* game/shared_work.h: the end of the main memory, which both processors use.
 *
 * From our own matched code; the names are ours. Plain C types, because our files define u32 in two
 * ways. The copy of the ROM header at 0x027ffe00 is in game/rom_header.h. */
#ifndef GAME_SHARED_WORK_H_
#define GAME_SHARED_WORK_H_

#include "game/console_settings.h"

typedef struct {
    unsigned char pad000[0x3c];
    unsigned int frameCount;           /* 0x03c */
    unsigned char pad040[0x40];
    ConsoleSettings settings; /* 0x080 */
    unsigned char pad0fc[0xec];
    unsigned int rtcReply[2];          /* 0x1e8: the clock's replies, see RtcCommonCallback */
    unsigned char pad1f0[0x198];
    unsigned int ready[2];     /* 0x388: callback tags of each processor */
    unsigned int unk390;
    unsigned short unk394;
    unsigned short pad396;
    unsigned short unk398;
    unsigned char pad39a[0x10];
    unsigned short touch[2];             /* 0x3aa: as TPi_TpCallback reads it */
} SharedWork;

#define SHARED_WORK ((SharedWork *)0x027ffc00)

/* Single members of it, for the code that reads them by their own address. */
#define FRAME_COUNT (*(volatile unsigned int *)0x027ffc3c)
#define CONSOLE_SETTINGS ((ConsoleSettings *)0x027ffc80)
#define SHARED_TOUCH ((unsigned short *)0x027fffaa)

/* What OS_ResetSystem leaves for the program that starts again. */
#define RESET_PARAMETER (*(unsigned int *)0x027ffc20)

/* BOOT_WITHOUT_CARD when the program did not start from the game card (guess: from download play).
 */
#define BOOT_SOURCE (*(unsigned short *)0x027ffc40)
#define BOOT_WITHOUT_CARD 2

/* X, Y and the lid, from the other processor. A 0 is a key that is held; the lid's bit is 1 while it
 * is closed. */
#define SHARED_KEYS (*(unsigned short *)0x027fffa8)
#define SHARED_KEYS_LID 0x8000

/* Two OSLockWords: who uses the game card and who uses the cartridge slot. */
#define CARD_BUS_LOCK 0x027fffe0
#define CARTRIDGE_BUS_LOCK 0x027fffe8

#endif /* GAME_SHARED_WORK_H_ */
