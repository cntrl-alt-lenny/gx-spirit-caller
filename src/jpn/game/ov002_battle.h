/* Ov002_ResetDuelState clears all 0x130 bytes of gOv002_Battle. */
#ifndef GAME_OV002_BATTLE_H_
#define GAME_OV002_BATTLE_H_

#include "ov002_field.h"
#include "ov002_ai_state.h"
#include "game/ov002_command_ids.h"

enum { ATTR_LIGHT = 1, ATTR_DARK = 2, ATTR_WIND = 6 };
enum { SCREEN_POINT_TO_SLOT = 7, SCREEN_CHOOSE_TARGET = 11 };
enum { PICK_TARGET = 11, PICK_TARGET_MASK = 1 << PICK_TARGET };
#define COMPUTER 1
#define MAX_DAMAGE 0xffff
#define NO_MODIFIER_RULE (-1)

/* Indices into the battle step table gOv002_BattleSteps. */
enum {
    START_BATTLE = 0,
    CHOOSE_ATTACKER = 1,
    CHOOSE_TARGET = 2,
    FINISH_ATTACK = 11,
    END_BATTLE = 12,
    BATTLE_CLEANUP = 13
};

#define SECOND_PLAYER DUEL_CMD_PLAYER_BIT

enum {
    EVENT_CALCULATE_DAMAGE = 13,
    EVENT_BEFORE_DAMAGE = 14,
    EVENT_DAMAGE = 15,
    EVENT_ATTACK = 18,
    EVENT_REPLY = 19,
    EVENT_BEFORE_CALCULATION = 20,
    EVENT_AFTER_DAMAGE = 21,
    EVENT_DESTROYED = 22,
    EVENT_END_BATTLE = 23
};

/* Trigger words put the event in bits 25..30 and the player in bit 31. */
#define TRIGGER_BITS(event) (((event) << 25) | 0x200000)
#define ATTACK_TRIGGER TRIGGER_BITS(EVENT_ATTACK)
#define AFTER_DAMAGE_TRIGGER TRIGGER_BITS(EVENT_AFTER_DAMAGE)
#define DESTRUCTION_TRIGGER TRIGGER_BITS(EVENT_DESTROYED)
#define CARD_TRIGGER(bits, p, s, id) \
    ((((u32)(p) << 31) & 0x80000000) | (bits) | (((u32)(s) << 16) & 0x1f0000) | (u16)(id))
#define SLOT_TRIGGER(p, s, id) CARD_TRIGGER(TRIGGER_BITS(0), p, s, id)
#define DAMAGE_TRIGGER(p, s, id) CARD_TRIGGER(TRIGGER_BITS(EVENT_DAMAGE), p, s, id)
#define STAT_TRIGGER(p, s, id) CARD_TRIGGER(TRIGGER_BITS(EVENT_CALCULATE_DAMAGE), p, s, id)
#define BATTLE_TRIGGER(p, s, id) CARD_TRIGGER(TRIGGER_BITS(EVENT_BEFORE_CALCULATION), p, s, id)

/* One of the two cards in the battle. */
typedef struct {
    int player;
    int slot;
    int mode;                       /* 0x08: not 0 when the card defends */
    int packed;                     /* 0x0c: the copy of the card, index * 2 + player */
    int id;
    int unk14;
    int unk18;
    int atk;                        /* 0x1c */
    int def;                        /* 0x20 */
    int type;                       /* 0x24 */
    int level;                      /* 0x28: stats +0x10 from Ov002_GetSlotLevel */
    int destroy;                    /* 0x2c */
    int unk30;
    int unk34;
} Ov002BattleCard;                  /* 0x38 bytes */

typedef struct {
    u32 amount;
    int source, slot;
    int target, targetSlot;
} Ov002BattleDamage;                /* 0x14 bytes */

/* The replay check compares the attacker and all five possible targets. */
typedef struct {
    int attackerCopy;
    int attackerCount;
    int targetCopy[MONSTER_SLOTS];
    int targetCount[MONSTER_SLOTS];
    int canAttack[MONSTER_SLOTS];
} AttackSnapshot;                   /* 0x44 bytes */

typedef struct {
    int player;
    int other;
    int direct;                     /* 0x08: the attack goes to the other player */
    int monsterCostHandled;         /* 0x0c: once per attack, including replays */
    int fieldCostHandled;           /* 0x10: Gravekeeper's Servant and Toll */
    int shortRoute;                 /* 0x14: request 20 starts in step 6 */
    int replay;                     /* 0x18: choose again, also set for a repeat attack */
    int slot;                       /* 0x1c */
    int otherSlot;                  /* 0x20 */
    int revealedId;                 /* 0x24: raw ID of the face-down target, else zero */
    int packed;                     /* 0x28: the attacking copy, index * 2 + player */
    Ov002BattleCard sides[2];       /* 0x2c */
    Ov002BattleDamage damage[2];    /* 0x9c */
    Ov002Slot savedSlots[2];        /* 0xc4: attacker first, then target, regardless of player */
    AttackSnapshot snapshot;        /* 0xec */
} Ov002Battle;                      /* 0x130 bytes */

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

typedef union {
    struct {
        u32 copy : 9;
        u32 player : 1;
        u32 slot : 4;
        u32 mode : 1;
        u32 revealed : 1;
        u32 unk16 : 1;
        u32 unk17 : 1;
        u32 pad18 : 14;
    } bits;
    u32 packed;
} FlipEvent;

typedef struct {
    u16 card;
    u16 player : 1;
    u16 pad2 : 15;
    int pad4[5];
} DestructionRequest;

typedef struct {
    u32 copy : 9;
    u32 controller : 1;
    u32 slot : 4;
    u32 mode : 1;
    u32 unk15 : 1;
    u32 unk16 : 1;
    u32 unk17 : 1;
    u32 sourcePlayer : 1;           /* whose card or effect did it; can be the controller too */
    u32 destination : 4;
    u32 pad23 : 9;
} DestructionEvent;

extern Ov002Battle gOv002_Battle;
#define BATTLE gOv002_Battle
/* These interior labels keep the original indexed loads and address literals. */
extern Ov002BattleCard gOv002_BattleSides[];
extern AttackSnapshot gOv002_AttackSnapshot;
extern char gOv002_Duel_SlotActive[]; /* First slot's active halfword. */
extern char gOv002_SlotEffectChains[]; /* Chain head. */
extern char gOv002_Duel_SlotFlags[]; /* Flags. */

#define PLAYER_OFFSET(p) (((p) & 1) * (int)sizeof(Ov002Player))
#define SLOT_OFFSET(s) ((s) * (int)sizeof(Ov002Slot))
#define ACTIVE(row, slot) (*(u16 *)(gOv002_Duel_SlotActive + (row) + SLOT_OFFSET(slot)))
#define CHAIN(row, slot) (*(u16 *)(gOv002_SlotEffectChains + (row) + SLOT_OFFSET(slot)))
#define FLAGS(row, slot) (*(u32 *)(gOv002_Duel_SlotFlags + (row) + SLOT_OFFSET(slot)))

extern int gOv002_PlayerTypes[];

void Ov002_SaveAttackChoices(AttackSnapshot *snapshot);

#endif /* GAME_OV002_BATTLE_H_ */
