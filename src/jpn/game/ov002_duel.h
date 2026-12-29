/* Ov002_ResetDuelState clears the whole duel state starting at the first player. */
#ifndef GAME_OV002_DUEL_H_
#define GAME_OV002_DUEL_H_

#include "game/types.h"
#include "game/ov002_ai_filter.h"

#include "ov002_card_word.h"
#include "game/deck_cards.h"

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

/* What the duel remembers about one copy of a card. */
typedef struct {
    u16 id : 13;
    u16 count : 2;
    u16 known : 1;
    union { u16 chain; u16 unk2; };
} Ov002CardRecord;

/* A slot or a card copy owns a list of lasting effects. Index zero ends the list.
 * Kinds below 6 use an effect key. Links use the source player and slot instead. */
typedef struct Ov002Node {
    union {
        u16 pair;
        u16 effectId;
        u16 source;                 /* player in the low byte, slot in the high byte */
    };
    union {
        struct {
            u16 kind : 4;
            u16 unk2 : 4;
            u16 unk3 : 8;
        };
        struct {
            u16 : 4;
            u16 parameter : 4;       /* countdown for kinds 1 and 2, options on links */
            u16 : 8;
        };
        struct {
            u16 : 5;
            u16 unk2High : 3;       /* the upper three bits of unk2: read alone for two cards */
            u16 : 8;
        };
    };
    u16 value;
    u16 next;
} Ov002Node;                        /* 8 bytes */

#define OV002_NODE_COUNT 256
#define OV002_COPY_COUNT 256

typedef struct {
    Ov002Player players[2];
    u32 flags;                      /* 0x10d0: bit 0 while a battle is worked out */
    u32 leavingSlots;               /* 0x10d4: bit slot + 16 * player: card is being taken off the field */
    u32 removeInstead;              /* 0x10d8: which cards are removed from play instead of going to the grave */
    int fieldSpell;                 /* 0x10dc: id of the field spell in force, 0 for none */
    int over;                       /* 0x10e0 */
    Ov002CardRecord records[OV002_COPY_COUNT];   /* 0x10e4: by index * 2 + player */
    Ov002Node nodes[OV002_NODE_COUNT];           /* 0x14e4 */
    int randomSeed;                 /* 0x1ce4 */
    int serial;                     /* 0x1ce8 */
    int turnPlayer;                 /* 0x1cec */
    u32 turnCount;                  /* 0x1cf0: turns ended so far */
    int timeUpTurn;                 /* 0x1cf4: turnCount when the time ran out, 0xffff before */
    u32 phase;                      /* 0x1cf8 */
    int savedPhase;                 /* 0x1cfc: phase that Last Turn came in */
    int winner;                     /* 0x1d00 */
    int duelKind;                   /* 0x1d04: 3 for a puzzle */
    int lethalCard;                 /* 0x1d08: id of the card that took the last life points */
    int linked;                     /* 0x1d0c: one player is on another console */
    int linkEnded;                  /* 0x1d10 */
    int idle;                       /* 0x1d14: nothing left to wait for before the next step */
    int duelStep;                   /* 0x1d18: index into the steps of a duel */
    int turnStep;                   /* 0x1d1c: index into the steps of a turn */
    u32 stepState;                  /* 0x1d20: state of the running duel or turn step */
    union { u32 phaseSubstep; u32 unk1d24; };
    u32 scanIndex;                  /* 0x1d28: place in a list that a turn step works through */
    u32 battleStep;                 /* 0x1d2c: index into the steps of the battle phase */
    u32 battleStepState;            /* 0x1d30: state of the running battle step */
    int endAfterBattle;             /* 0x1d34: no second main phase */
    int lastTurnState;              /* 0x1d38: state of the handler of Last Turn */
    int recheckField;               /* 0x1d3c: a command ran: look at lasting effects again */
    int recheckCount;               /* 0x1d40: stops rechecks that never end */
    int dialogResult;               /* 0x1d44: what was chosen in the last message box or list */
    int selectionKind;              /* 0x1d48: what may be picked on the field, 0 for no selection */
    int selectionActive;            /* 0x1d4c */
    int selectionDone;              /* 0x1d50: a card was picked */
    int actionRunning;              /* 0x1d54: selectedAction is being carried out */
    int selectionCard;              /* 0x1d58: id of the card that asks for it, or a small number */
    int selectedId;                 /* 0x1d5c: card that was picked */
    int selectedCopy;               /* 0x1d60: its index * 2 + player */
    int selectedAction;             /* 0x1d64: 11: picked as a target; 13 + phase: go to that phase */
    int actionState;                /* 0x1d68 */
    int selectionPlayer;            /* 0x1d6c: who picks */
    int selectedPlayer;             /* 0x1d70: whose card was picked */
    u32 selectedArea;               /* 0x1d74: under 11 a slot; 11 hand, 12 extra, 13 deck, 14 grave, 15 removed */
    int selectedIndex;              /* 0x1d78: place in the area; slot = selectedArea + selectedIndex */
    int actionSlot;                 /* 0x1d7c: slot that the picked card goes to */
    union { int unk1d80, actionBlockReason; };
    int selectionFilter;            /* 0x1d84: function that says whether a card may be picked */
    int commandState;               /* 0x1d88: state of the running command */
    int requestRemote;              /* 0x1d8c: 2: ask the other console, 1: asked, or answering its request */
    int requestActive;              /* 0x1d90 */
    int requestPlayer;              /* 0x1d94: who must answer */
    int requestKind;                /* 0x1d98: 1 to 23 */
    int requestState;               /* 0x1d9c */
    u16 requestValues[8];           /* 0x1da0: the question; meaning depends on requestKind */
    u16 replyValues[8];             /* 0x1db0: the answer; meaning depends on requestKind */
} Ov002Duel;                        /* 0x1dc0 bytes */

extern Ov002Duel gOv002_Duel;

void Ov002_ClearDuelBytes(void *dst, int size);
unsigned int Ov002_CountSetBits(unsigned int bits);
int Ov002_DecideDuelWinner(void);
void Ov002_EndDuelWithPlayerLoss(int loser);
unsigned short Ov002_GetSpiritCardId(int spiritIndex);
int Ov002_InitDuel(void);
int Ov002_InitKind1Duel(void);
void Ov002_InitPlayerDecks(int player, DeckCards *lists);
int Ov002_InitPuzzleDuel(char *script);
/* Keep the full card ID here to avoid an extra narrowing step in the screen command. */
int Ov002_IsCurrentSpiritCard(int cardId);
void Ov002_LoadPuzzleDuel(char *script, ...);
void Ov002_MarkDuelTimeUp(void);
int Ov002_NextDuelRandom15(void);
int Ov002_ParsePuzzleLine(char *line);
unsigned int Ov002_Random(unsigned int upperBound);
int Ov002_ReadPuzzleLine(char *line, int capacity, char **script);
void Ov002_ResetDuelState(void);
void Ov002_SetActiveCardFlag5(int player, int cardId);
void Ov002_SetDuelFlag(int bit, int set);
void Ov002_SetPlayerFlag(int player, int bit, int enabled);
int Ov002_SkipInitialDuelStep(void);
void Ov002_UpdateDuelTimers(void);
void Ov002_WriteSlotFlag(int player, int slot, int bit, int enabled);

#endif /* GAME_OV002_DUEL_H_ */
