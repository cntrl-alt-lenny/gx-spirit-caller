#ifndef GAME_OV002_CHAIN_STATE_H_
#define GAME_OV002_CHAIN_STATE_H_

#include "ov002_effect.h"

enum { MAX_PENDING_EFFECTS = 32, MAX_CHAIN_LINKS = 16, MAX_EVENTS = 32 };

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
    union {
        u32 start;                  /* first copy for fusion selection */
        volatile int targetCursor;  /* CommandShowTarget reloads the index after writing a target */
        int nextExtraTarget;        /* 0x494: next place to write in extraTargets */
    };
    union { u16 extraTargets[128], copies[128]; }; /* 0x498 */
    int building;                   /* 0x598 */
    int buildState;
    int resolving;
    int resolveState;
    int resolveResult;              /* 0x5a8: zero when finished */
    /* Each resolver uses the next two words for its own counters or choices. */
    union { int targetIndex, summonSlot, resolveValue; u32 resolveFlags; };
    union { int dieAttempt, resolveValue2; };
    int startState;
    int choiceState;
    int handlerState;
    int recheckingSlot;             /* 0x5c0 */
    union {
        char pad5c4[8];
        struct { int ignoreSpellTrapImmunity, blockSpecialSummon; };
    };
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
    int fusionId;                   /* 0x69c */
    int fusionCopy;
    union { int summonValue6a4; u32 required; };
    /* Step 0x64 reuses the match count and material codes for attack and slot indices. */
    union { int summonValue6a8, ambiguousMatches, totalAttack; };
    u32 index;                      /* number chosen, then next material to move */
    int blockSubstitutes;
    union { int materialCodes[5], materialBySlot[5]; };
} Ov002Chain;                       /* 0x6c8 bytes, cleared by Ov002_ResetDuelState */

extern Ov002Chain gOv002_Chain;

#endif
