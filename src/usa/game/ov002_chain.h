/* Pending effects move into the chain in order. Replies join it directly.
 * Each link runs Start and Choose on the way in, then Resolve in reverse order. */
#ifndef GAME_OV002_CHAIN_H_
#define GAME_OV002_CHAIN_H_

#include "ov002_field.h"
#include "game/ov002_command_ids.h"
#include "game/card_ids.h"

/* Shared markers can use another card's ID, even if that card is absent. */
enum {
    EFFECT_KEY_ACTIVATION = ROYAL_MAGICAL_LIBRARY, /* value is the activating copy */
    EFFECT_KEY_CHAIN_LENGTH = BLAST_ASMODIAN,
    EFFECT_KEY_TARGETED = SPIRIT_REAPER
};

enum { CARD_TYPE_SPELL = 0x16, CARD_TYPE_TRAP = 0x17 };
enum { NO_EFFECT_SLOT = 16 };

enum { MAX_PENDING_EFFECTS = 32, MAX_CHAIN_LINKS = 16, MAX_EVENTS = 32 };
enum { QUEUE_PENDING = 0, APPEND_REPLY = 1 };
enum { SELECT_EVENT_REPLY = 4, SELECT_CHAIN_REPLY = 5, ACTION_ACTIVATE = 3 };

typedef struct {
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

typedef struct {
    Ov002Effect pending[MAX_PENDING_EFFECTS];
    Ov002Effect links[MAX_CHAIN_LINKS]; /* 0x300: separately addressed at 022ce4a8 */
    int count;                      /* 0x480: links remaining */
    int current;
    union {
        int scan;                   /* 0x488: next link to show while building */
        int chainLength;            /* saved before resolution consumes the links */
    };
    Ov002Effect *effect;
    u32 pendingCount;
    char pad494[4];
    u16 extraTargets[128];          /* 0x498 */
    int building;                   /* 0x598 */
    int buildState;
    int resolving;
    int resolveState;
    int resolveResult;              /* 0x5a8: zero when finished */
    int targetIndex;
    int dieAttempt;
    int startState;
    int choiceState;
    int handlerState;
    int recheckingSlot;             /* 0x5c0 */
    char pad5c4[8];
    int eventDepth;                 /* 0x5cc: nested groups collect events together */
    int eventGroup;
    u32 eventCount;
    int suppressEvents;
    u8 events[MAX_EVENTS];          /* 0x5dc */
    u32 details[MAX_EVENTS];        /* 0x5fc */
    int chainReplyState;            /* 0x67c */
    int eventReplyState;
    int replyPlayer;
    int awaitingReply;
    int hasReply;
    int unk690;
    int linkReplyState;
    int replyingToChain;
    char pad69c[8];
    int summonValue6a4;
    int summonValue6a8;
    char pad6ac[0x1c];
} Ov002Chain;                       /* 0x6c8 bytes, cleared by Ov002_ResetDuelState */

extern Ov002Chain data_ov002_022ce1a8;
extern Ov002Effect data_ov002_022ce4a8[];
#define EFFECTS data_ov002_022ce1a8
#define LINKS data_ov002_022ce4a8

/* This interior label keeps the original references to the second halfword. */
typedef struct {
    u16 player : 1;
    u16 slot : 5;
    u16 : 10;
    u16 pad2[11];
} Ov002LinkLocation;
extern Ov002LinkLocation data_ov002_022ce4aa[];

typedef int (*Ov002EffectHandler)(void *effect, int context);
typedef int (*Ov002SlotTest)(void *effect, int player, int slot);

typedef struct {
    u32 id;
    Ov002EffectHandler resolve;
    Ov002SlotTest fitsSlot;
    Ov002EffectHandler canActivate;
    Ov002EffectHandler start;
    Ov002EffectHandler choose;
} Ov002EffectRecord;

Ov002EffectRecord *Ov002_FindEffectRecord(Ov002Effect *effect);

#endif /* GAME_OV002_CHAIN_H_ */
