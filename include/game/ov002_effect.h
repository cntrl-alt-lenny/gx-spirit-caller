/* The record of one activated or pending effect. Apart from the chain in ov002_chain.h, so that a
 * file with its own view of the chain can still name the record. */
#ifndef GAME_OV002_EFFECT_H_
#define GAME_OV002_EFFECT_H_

#include "types.h"

/* Events from 24 on; the lower numbers are in ov002_turn.h, ov002_summon.h and ov002_battle.h.
 * Ov002_FindEffectRecord redirects category 2 to the Spell/Trap table for event 35. */
enum {
    EVENT_LINKED = 24,              /* one slot was linked to another */
    EVENT_CARD_DRAWN = 25,
    EVENT_RETURNED_FROM_GRAVE = 26,
    EVENT_SLOT_DEPARTURE = 27,
    EVENT_DISCARD = 29,
    EVENT_LEFT_FOR_PILE = 30,       /* the destination is the graveyard or the removed cards */
    EVENT_FORCED_ACTIVATION = 34,   /* no card can answer it, see Ov002_CanReplyToChainLink */
    EVENT_USE_SPELL_TRAP_TABLE = 35
};

/* Ov002Effect.category: the table Ov002_FindEffectRecord searches. */
enum { PLAYED_SPELL_TRAP = 0, ON_FIELD_TRIGGER = 1, OFF_FIELD_TRIGGER = 2, PLAYER_STARTED = 3 };

typedef union {
    struct {
        u32 copy : 9;
        u32 controller : 1;
        u32 slot : 4;
        u32 battlePosition : 1;
        u32 countsAsDestroyed : 1;     /* destroyed, or a tribute queued in battle */
        u32 battleLoss : 1;
        u32 faceUp : 1;                /* The slot active bit. */
        u32 sourcePlayer : 1;           /* whose card or effect did it; can be the controller too */
        u32 destination : 4;
        u32 skipCheck : 1;
        u32 pad24 : 8;
    };
    u32 raw;
} SlotDepartureEvent;

typedef union {
    u32 raw;
    struct {
        u32 copy : 9;
        u32 handPlayer : 1;
        u32 bit10 : 1;
        u32 sourcePlayer : 1;
        u32 destination : 4;
        u32 : 16;
    };
    struct { u32 : 9, player : 1, : 22; };
} Ov002PileDeparture;

typedef Ov002PileDeparture HandDeparture;

typedef struct {
    u32 copy : 9;
    u32 player : 1;
    u32 slot : 4;
    u32 position : 1;
    u32 faceUp : 1;
    u32 opposingSide : 1;
    u32 flag17 : 1;
    u32 distinct : 2;               /* adjacent repeats count as one tribute */
    u32 : 12;
} Ov002SummonEvent;

/* The pre-damage event leaves the direct bit unwritten. */
typedef union {
    u32 packed;
    struct {
        u32 amount : 16;
        u32 source : 1;
        u32 slot : 4;
        u32 target : 1;
        u32 targetSlot : 4;
        u32 direct : 1;
        u32 pad27 : 5;
    } bits;
} DamageEvent;

/* Each number in the chain's event list selects the view of the corresponding word. */
typedef union {
    struct {
        u32 copy : 9;
        u32 player : 1;
        u32 slot : 4;
        u32 : 2;
        u32 bit16 : 1;
        u32 : 15;
    };
    u32 raw;
    DamageEvent damage;
    SlotDepartureEvent departure;
    struct { u32 : 10, bit10 : 1, : 21; };
    Ov002SummonEvent summon;
    struct { u32 copy : 9, player : 1, hasReason : 1, : 21; } draw;
} Ov002EventDetail;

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
        struct {
            u16 choiceOK : 1;
            u16 activationNegated : 1;
            u16 effectNegated : 1;
            u16 sendToGrave : 1;
            u16 trapsProtected : 1;
            u16 modifiedByReply : 1;
            u16 copy : 9;
            u16 unk15 : 1;
        };
    };
    union {
        /* choiceCount also selects the next choice to test. */
        struct { u16 targetCount : 8, choiceCount : 8; };
        struct { u16 : 8, statStored : 8; };
        struct { u16 : 8, testStage : 8; };
    };
    union {
        struct {
            union {
                Ov002PackedTarget packedTargets[5];
                u16 targets[5];     /* Further targets use the shared ring at 022ce720. */
                struct { u16 index, tributeCount, ownerMask; } ritual;
                struct { u16 slotMasks[2], removedCount; } removal;
                u16 discardChoice;
            };
            u16 targetBase;         /* where the further targets start in the ring */
        };
        u16 targetsAndBase[6];      /* the five targets; the last entry is targetBase */
    };
    union {                         /* 0x14: event details or effect-specific data */
        u32 value;
        SlotDepartureEvent departure;
        DamageEvent damage;
        Ov002EventDetail detail;
        u16 stats[2];
        HandDeparture handDeparture;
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

/* Slot checks for immunity, targeting, destruction and equipping, respectively. */
int Ov002_IsSlotUnaffectedByEffect(Ov002Effect *effect, int player, int slot);
int Ov002_CanTargetSlot(Ov002Effect *effect, int player, int slot);
int Ov002_CanEffectDestroySlot(Ov002Effect *card, int side, int slot, int check);
int Ov002_MeetsEquipRules(Ov002Effect *self, int player, int slot);

/* Build the list filter and record an off-field target. */
int Ov002_GetCardListArgument(Ov002Effect *self);
void Ov002_AddListTarget(Ov002Effect *self, int player, int area, int copy);

int Ov002_CanActivateEffect(Ov002Effect *effect, Ov002Effect *context);
int Ov002_CanEffectDestroyMonster(Ov002Effect *effect);
int Ov002_CanOpposingCardDestroySlot(int player, int slot, int cardId, int sourceSlot, int check);
int Ov002_CanRetargetEquip(int player, int slot, int targetPlayer, int targetSlot);
void Ov002_ChangeEquipTarget(u16 equip, u16 target);
int Ov002_CountFittingMonsterSlots(void *effect);
int Ov002_CountFittingSlots(Ov002Effect *effect);
int Ov002_CountFittingSlotsOf(Ov002Effect *effect, int player);
int Ov002_EffectFitsSlot(Ov002Effect *effect, int player, int slot);
int Ov002_EffectFitsUnmarkedSlot(Ov002Effect *effect, int player, int slot);
int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
int Ov002_FindExtremeMonsterStat(Ov002Effect *p, unsigned short *out);
void Ov002_FlipCardByEffect(const Ov002Effect *effect, int player, int slot, int checkFlip);
int Ov002_GetFittingSlots(void *effect);
int Ov002_GetFittingSlotsInCurrentMode(Ov002Effect *effect);
int Ov002_GetSpellImmunityMask(int player, int slot);
int Ov002_GetTargetCopy(Ov002Effect *effect, int index);
/* The effect holds five targets. Further targets wrap around a shared buffer. */
u16 Ov002_GetTargetSlot(Ov002Effect *effect, int index);
int Ov002_GetTrapImmunityMask(int player, int slot);
/* Return one if the completed selection was a target pick. */
int Ov002_IsTargetPicked(void);
int Ov002_IsTargetStillThere(Ov002Effect *effect, int index, int *location);
int Ov002_IsUnaffectedBySpell(int player, int slot, int opposingEffect);
int Ov002_IsUnaffectedByTrap(int player, int slot, int opposingEffect);
void Ov002_RefreshMovedTargetSlot(Ov002Effect *self, int index);
void Ov002_TrySetFaceDownDefence(Ov002Effect *effect, int player, int slot);

#endif /* GAME_OV002_EFFECT_H_ */
