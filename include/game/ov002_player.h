/* The player row and its twelve slots. */
#ifndef GAME_OV002_PLAYER_H_
#define GAME_OV002_PLAYER_H_

#include "ov002_card_word.h"

/* The older field names remain aliases for files that still use them. */
typedef struct Ov002Slot {
    Ov002CardWord card;
    u16 serial;                     /* 0x04: counts up with every card placed */
    union { u16 battlePosition; u16 value; }; /* 0x06 */
    union { u16 faceUp; u16 active; }; /* 0x08 */
    u16 chain;                      /* 0x0a: first entry in Ov002Duel.nodes */
    u32 counter;                    /* 0x0c */
    u32 flags;                      /* 0x10 */
} Ov002Slot;                        /* 0x14 bytes */

/* Bits of Ov002Slot.flags in a card slot, by the number that Ov002_WriteSlotFlag and
 * Ov002_QueueSetSlotFlag take. Test one with (flags >> BIT) & 1. */
enum {
    SLOT_NOT_OWNER_BIT = 0,             /* the controller is not the owner of the card */
    SLOT_ACTIVATION_PENDING_BIT = 1,    /* a Spell or Trap turned face up and has not resolved */
    SLOT_SUMMON_PENDING_BIT = 2,        /* a monster placed or flipped, its summon not yet done */
    SLOT_SEND_TO_GRAVE_AFTER_CHAIN_BIT = 3,
    SLOT_EFFECT_MARK_BIT = 5,           /* a mark of the card's own effect; each card has its use */
    SLOT_EFFECTS_DISABLED_BIT = 6,
    SLOT_WAS_FACE_UP_BIT = 8,           /* the card has been face up in this slot */
    SLOT_SET_THIS_TURN_BIT = 20,
    SLOT_POSITION_CHANGE_BLOCKED_BIT = 21,
    SLOT_ATTACK_USED_BIT = 22,
    SLOT_SECOND_ATTACK_USED_BIT = 23
};

enum {
    SLOT_SET_THIS_TURN = 1 << SLOT_SET_THIS_TURN_BIT,
    SLOT_POSITION_CHANGE_BLOCKED = 1 << SLOT_POSITION_CHANGE_BLOCKED_BIT,
    SLOT_ATTACK_USED = 1 << SLOT_ATTACK_USED_BIT,
    SLOT_SECOND_ATTACK_USED = 1 << SLOT_SECOND_ATTACK_USED_BIT
};

/* Not zero while the card's activation or summon is still pending. */
#define SLOT_PENDING(flags) \
    ((((flags) >> SLOT_ACTIVATION_PENDING_BIT) | ((flags) >> SLOT_SUMMON_PENDING_BIT)) & 1)
/* The card's effect applies: face up, not disabled, and nothing pending. */
#define EFFECT_ACTIVE(face, flags) \
    (((face) & ~(((flags) >> SLOT_EFFECTS_DISABLED_BIT) & 1)) & ~SLOT_PENDING(flags))

/* Bits of slots[PLAYER_EFFECTS].flags, which belong to the player and not to a card, by the
 * number that Ov002_SetPlayerFlag and Ov002_QueueSetPlayerFlag take. */
enum {
    PLAYER_SKIP_DRAW_BIT = 0,           /* the next Draw Phase is skipped */
    PLAYER_HAND_OPEN_BIT = 1,           /* the hand is shown to the other side */
    PLAYER_HAND_SHOWN_BIT = 2,          /* a hand card was seen: shuffle the hand */
    PLAYER_SUMMON_USED_BIT = 17,        /* this turn's Normal Summon or Set is used */
    PLAYER_TURN_SKIPPED_BIT = 24,       /* Gamble: the phases of this turn do nothing */
    PLAYER_LOST_MONSTER_BIT = 25        /* a monster of the player went from the field to the
                                           Graveyard; Last Will asks for it */
};

enum {
    PLAYER_HAND_SHOWN = 1 << PLAYER_HAND_SHOWN_BIT,
    PLAYER_LOST_MONSTER = 1 << PLAYER_LOST_MONSTER_BIT
};

typedef struct {
    int lifePoints;
    int nextIndex;                  /* 0x004: number for the next new copy */
    int lastIndex;                  /* 0x008: the last number of the starting cards */
    u32 handCount;                  /* 0x00c */
    u32 deckCount;                  /* 0x010 */
    u32 graveCount;                 /* 0x014 */
    u32 extraCount;                 /* 0x018 */
    u32 removedCount;               /* 0x01c */
    int failedDraw;                 /* 0x020: tried to draw from an empty deck */
    char pad24[4];
    int matchWinCard;               /* 0x028: lethal direct attack, checked for result 8 */
    int result;                     /* 0x02c: how the player won */
    Ov002Slot slots[12];            /* 0x030 */
    Ov002CardWord hand[80];         /* 0x120 */
    Ov002CardWord deck[80];         /* 0x260 */
    Ov002CardWord extra[30];        /* 0x3a0 */
    Ov002CardWord grave[110];       /* 0x418 */
    Ov002CardWord removed[110];     /* 0x5d0 */
    u16 removedValues[112];         /* 0x788: one for each removed card */
} Ov002Player;                      /* 0x868 bytes */

#endif
