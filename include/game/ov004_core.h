/* game/ov004_core.h — shared declarations for overlay 004. */
#ifndef GAME_OV004_CORE_H_
#define GAME_OV004_CORE_H_

#include "types.h"

/* Overlay 004 screen state. The first 0x30 bytes are the task node that
 * func_02031d0c releases. A handler runs its entry code once when `entered` is
 * set, and moves on by writing the next state, setting `entered` and clearing
 * `step`. Partial: the object goes on past 0x264, to 0x448 at least (the five
 * widgets func_ov004_021d4e0c keeps from 0x27c). */
typedef struct {
    char node[0x30];
    int state;          /* 0x30 */
    int unk34;
    int entered;        /* 0x38 */
    u32 step;           /* 0x3c */
    int waitState;      /* 0x40: func_ov004_021d56fc moves here ... */
    u32 waitTime;       /* 0x44: ... after this many steps */
    int unk48;
    int unk4c;
    char text[0x200];   /* 0x50 */
    char unk250[8];
    int message;        /* 0x258 */
    int unk25c;
    s8 unk260;
} Ov004State;

#endif /* GAME_OV004_CORE_H_ */
