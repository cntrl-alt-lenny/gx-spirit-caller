/* game/ov002_core.h: overlay 2, the duel. */
#ifndef GAME_OV002_CORE_H_
#define GAME_OV002_CORE_H_

#include "types.h"

/* Working stats of one card on the field. Ov002_ComputeBaseCardStats fills in the id
 * and the base values, Ov002_ComputeCardStats the rest. A set bit in a mask
 * switches off effects from the card's own side (1) or the other side (2). */
typedef struct Ov002CardStats {
    int id;
    int kind;           /* 0x04 */
    union { int unk08, attribute; };
    u32 flags;          /* 0x0c */
    union { int unk10, level; };
    int attack;         /* 0x14 */
    int defense;        /* 0x18 */
    int baseAttack;     /* 0x1c */
    int baseDefense;    /* 0x20 */
    int mask24;
    int mask28;
} Ov002CardStats;

#endif /* GAME_OV002_CORE_H_ */
