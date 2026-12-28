#ifndef GAME_CARD_MONSTER_H_
#define GAME_CARD_MONSTER_H_

#include "game/types.h"

/* Both views use the same 24-byte row. Three final words carry linker relocations. */
typedef struct {
    short id, index;
    short palette;
    short x, y, z;
    short secondX, secondY, secondZ;
    short scale;
    union {
        u32 word;
        struct {
            u8 unk14[2];
            u8 kind, sub;
        } bytes;
    } tail;
} CardMonster;

typedef struct {
    CardMonster entries[615]; /* 614 cards followed by id -1. */
    u8 unexplained[4];
} CardModelTable;

extern CardModelTable gCardModels;
extern u32 gCardModelCount;
extern int Card_GetMonsterVisualId(int value);

#endif
