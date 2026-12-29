#ifndef GAME_OV002_TURN_VIEW_H_
#define GAME_OV002_TURN_VIEW_H_

#include "game/types.h"

struct Ov002Effect;

/* Some functions address the duel through a label 0x1000 bytes into it.
 * The offsets here are relative to that label, not the start of Ov002Duel. */
typedef struct {
    char pad0[0xd0];
    u32 flags;
    u32 leavingSlots;               /* 0xd4: DUEL.leavingSlots */
    char padd8[8];
    int over;
    char pade4[0xc00];
    u32 randomSeed;
    int serial;
    int turnPlayer;                 /* 0xcec */
    u32 turnCount;
    int timeUpTurn;
    int phase;
    int savedPhase;
    int winner;
    int duelKind;
    int lethalCard;
    int linked;                     /* 0xd0c */
    int linkEnded;
    int idle;
    int duelStep;
    int turnStep;
    u32 stepState;
    u32 phaseSubstep;
    u32 scanIndex;
    u32 battleStep;
    char padd30[12];
    int recheckField;
    int recheckCount;
    int dialogResult;
    union {
        char padd48[8];
        struct { int selectionKind, selectionActive; };
    };
    int selectionDone;
    int actionRunning;
    int selectionCard;
    int selectedId;
    int selectedCopy;
    int selectedAction;
    int actionState;
    int selectionPlayer;
    int selectedPlayer;
    u32 selectedArea;
    int selectedIndex;
    char padd7c[4];
    union { int unkd80, actionBlockReason; };
    union {
        int (*filter)(int player, int area, int index); /* kinds 7 and 9 */
        int (*slotTest)(struct Ov002Effect *, int player, int slot); /* kinds 8 and 10 */
        int selectionFilter;
    };
    char padd88[4];
    int requestRemote;              /* 0xd8c */
    int requestActive;
    int requestPlayer;
    u32 requestKind;
    int requestState;
    u16 requestValues[8];
    u16 replyValues[8];
} Ov002TurnView;

extern Ov002TurnView data_ov002_022d008c;

#endif
