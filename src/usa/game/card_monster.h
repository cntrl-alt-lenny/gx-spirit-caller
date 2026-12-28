#ifndef GAME_CARD_MONSTER_H_
#define GAME_CARD_MONSTER_H_

#include "game/types.h"

/* Each monster model has one row in the table in main. The last row has id -1. */
typedef struct {
    short id;                       /* of the card */
    short index;                    /* its own line */
    short unk4;
    short x, y, z;                  /* 0x06 */
    short secondX, secondY, secondZ;        /* 0x0c: in the second view */
    short unk12;
    char pad14[3];
    u8 unk17;
} CardMonster;                      /* 0x18 bytes */
extern CardMonster gCardModels[];
extern int Card_GetMonsterVisualId(int value);             /* the card whose line this one shares */

#endif
