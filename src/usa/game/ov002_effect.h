/* The record of one activated or pending effect. Apart from the chain in ov002_chain.h, so that a
 * file with its own view of the chain can still name the record. */
#ifndef GAME_OV002_EFFECT_H_
#define GAME_OV002_EFFECT_H_

#include "game/types.h"

enum { EVENT_CARD_DRAWN = 25, EVENT_SLOT_DEPARTURE = 27 };

typedef union {
    struct {
        u32 copy : 9;
        u32 controller : 1;
        u32 slot : 4;
        u32 battlePosition : 1;
        u32 countsAsDestroyed : 1;     /* destroyed, or a tribute queued in battle */
        u32 unk16 : 1;
        u32 faceUp : 1;                /* The slot active bit. */
        u32 sourcePlayer : 1;           /* whose card or effect did it; can be the controller too */
        u32 destination : 4;
        u32 skipCheck : 1;
        u32 pad24 : 8;
    };
    struct {
        u32 : 16;
        u32 battleLoss : 1;         /* marked for battle destruction */
        u32 : 15;
    };
    u32 raw;
} SlotDepartureEvent;

typedef struct {
    u16 player : 1, slot : 4, copy : 9, state : 2;
} Ov002PackedTarget;

typedef union {
    u16 raw[128];
    Ov002PackedTarget packed[128];
} Ov002TargetRing;

extern Ov002TargetRing gOv002_ExtraTargets;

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
        struct { u16 : 4, trapsProtected : 1, modifiedByReply : 1, : 10; };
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
    union {
        struct { u16 targetCount : 8, unk7 : 8; };
        struct { u16 : 8, choiceCount : 8; }; /* also the next choice to test */
        struct { u16 : 8, statStored : 8; };
        struct { u16 : 8, testStage : 8; };
    };
    union {
        Ov002PackedTarget packedTargets[5];
        u16 targets[5];             /* Further targets use the shared ring at 022ce640. */
        struct { u16 index, tributeCount, ownerMask; } ritual;
        struct { u16 slotMasks[2], removedCount; } removal;
        u16 discardChoice;
    };
    u16 targetBase;
    union {                         /* 0x14: event details or effect-specific data */
        u32 value;
        SlotDepartureEvent departure;
        struct {
            u32 eventCopy : 9;
            u32 eventPlayer : 1;
            u32 eventSlot : 4;
            u32 valueBit14 : 1;
            u32 valueBit15 : 1;
            u32 : 1;
            u32 valueBit17 : 1;
            u32 valueBit18 : 1;
            u32 valueBits19_22 : 4;
            u32 : 9;
        };
        struct {
            u32 : 11;
            u32 valueBit11 : 1;
            u32 : 6;
            u32 valueBits18_19 : 2;
            u32 : 1;
            u32 valueBit21 : 1;
            u32 : 10;
        };
    };
} Ov002Effect;                      /* 0x18 bytes, also sent over the link */

/* Both write into the effect's targets: a chosen field slot, or a plain value. */
void Ov002_AddTarget(Ov002Effect *effect, int player, int slot);
void Ov002_AppendEffectChoice(Ov002Effect *effect, u16 value);

#endif /* GAME_OV002_EFFECT_H_ */
