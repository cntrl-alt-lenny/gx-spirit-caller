/* The record of one activated or pending effect. Apart from the chain in ov002_chain.h, so that a
 * file with its own view of the chain can still name the record. */
#ifndef GAME_OV002_EFFECT_H_
#define GAME_OV002_EFFECT_H_

#include "game/types.h"

typedef struct Ov002Effect {
    u16 id;
    union {
        u16 locationFlags;
        struct {
            u16 player : 1;
            u16 slot : 5;
            u16 event : 6;
            u16 category : 2;        /* selects the handler table */
            u16 swapPlayer : 1;      /* XOR with player for the acting side */
            u16 startOK : 1;
        };
    };
    union {
        u16 copyFlags;
        struct {
            u16 choiceOK : 1;
            u16 activationNegated : 1;
            u16 effectNegated : 1;
            u16 sendToGrave : 1;
            u16 unk4 : 1;
            u16 unk5 : 1;
            u16 copy : 9;
            u16 unk15 : 1;
        };
    };
    u16 targetCount : 8;
    u16 unk7 : 8;
    u16 targets[5];                 /* further targets use the shared ring at 022ce640 */
    u16 targetBase;
    u32 value;                      /* 0x14: event details or effect-specific data */
} Ov002Effect;                      /* 0x18 bytes, also sent over the link */

/* Both write into the effect's targets: a chosen field slot, or a plain value. */
void Ov002_AddTarget(Ov002Effect *effect, int player, int slot);
void Ov002_AppendEffectChoice(Ov002Effect *effect, u16 value);

#endif /* GAME_OV002_EFFECT_H_ */
