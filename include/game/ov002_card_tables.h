/* game/ov002_card_tables.h: the tables of overlay 2 that lead from a card number to its functions.
 *
 * Proven: the offsets, and what each function is called for, from the code that calls it.
 * Ov002_FindEffectRecord searches the tables of CardEffect and Ov002_FindCardListHandlerIndex the one of the cards
 * an effect offers, so these are sorted by card number. */
#ifndef GAME_OV002_CARD_TABLES_H_
#define GAME_OV002_CARD_TABLES_H_

/* The places of one table take functions with different parameters, so none are given here. */
typedef int CardFunction();

/* What one card does; 0 where it has nothing of its own for that step. */
typedef struct {
    unsigned int card;
    CardFunction *resolve;          /* 0x04: carries the effect out */
    CardFunction *fitsSlot;         /* 0x08: does the effect concern the card in this slot? */
    CardFunction *canActivate;      /* 0x0c: may it be used now? */
    CardFunction *start;            /* 0x10: the first step: a question, a cost, a mark */
    CardFunction *choose;           /* 0x14: the second step, mostly the choice of a target */
} CardEffect;                       /* 0x18 bytes */

/* The computer's test whether to use a card. */
typedef struct {
    unsigned int card;
    CardFunction *function;
} CardFunctionEntry;                /* 8 bytes */

/* A card that can act from the Extra Deck, the Deck or the Graveyard. */
typedef struct {
    unsigned int card;
    int area;                       /* 12 to 14 */
    CardFunction *canRun;           /* called with player and card */
    CardFunction *run;              /* called with player, card and copy; some ignore the copy */
} AreaAction;                       /* 0x10 bytes */

extern const AreaAction gOv002_AreaActions[27];

/* Both list callers pass all three arguments and read the count from gOv002_CardList. */
typedef void CardListFunction(int player, int card, int arg);

typedef struct {
    unsigned int card;
    CardListFunction *function;
} CardListEntry;                    /* 8 bytes */

extern CardListEntry gOv002_CardListHandlers[391];
int Ov002_FindCardListHandlerIndex(unsigned int key);

typedef struct {
    unsigned int id;
    unsigned int askPlayer;
} Ov002EndPhasePlayerEffect;

extern const Ov002EndPhasePlayerEffect gOv002_EndPhasePlayerEffects[5];
extern const unsigned short gOv002_SpiritCardIds[16];

extern const CardFunctionEntry gOv002_AiChainReplyRules[93];
extern const CardFunctionEntry gOv002_AiEventReplyCards[202];
extern const CardFunctionEntry gOv002_AiClosingPlayCards[87];
extern const CardFunctionEntry gOv002_AiOpeningPlayRules[67];
extern const CardFunctionEntry gOv002_AiBattleCards[4];
extern const CardFunctionEntry gOv002_AiNoAttackCardRules[5];
extern const CardFunctionEntry gOv002_AiCardRules[276];
extern const CardFunctionEntry gOv002_AiMainPhaseOneCards[185];
extern const CardEffect gOv002_Category0Effects[812];
extern const CardEffect gOv002_Category1EffectRecords[477];
extern const CardEffect gOv002_Category2EffectRecords[193];
extern const CardEffect gOv002_PlayerStartedEffects[224];

#endif /* GAME_OV002_CARD_TABLES_H_ */
