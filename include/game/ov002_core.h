/* game/ov002_core.h — shared declarations for overlay 002. */
#ifndef GAME_OV002_CORE_H_
#define GAME_OV002_CORE_H_

#include "types.h"

/* Working stats of one card on the field. func_ov002_021c46a8 fills in the id
 * and the base values, func_ov002_021c4c9c the rest. A set bit in a mask
 * switches off effects from the card's own side (1) or the other side (2). */
typedef struct {
    int id;
    int kind;           /* 0x04 */
    int unk08;
    u32 flags;          /* 0x0c */
    int unk10;
    int attack;         /* 0x14 */
    int defense;        /* 0x18 */
    int baseAttack;     /* 0x1c */
    int baseDefense;    /* 0x20 */
    int mask24;
    int mask28;
} Ov002CardStats;

#endif /* GAME_OV002_CORE_H_ */
