/* game/ov002_card_tables.h: the tables of overlay 2 that lead from a card number to its functions.
 *
 * Proven: the offsets, and what each function is called for, from the code that calls it.
 * Ov002_FindEffectRecord searches the tables of CardEffect and Ov002_FindCardListHandlerIndex the one of the cards
 * an effect offers, so these are sorted by card number. */
#ifndef GAME_OV002_CARD_TABLES_H_
#define GAME_OV002_CARD_TABLES_H_

/* The lengths of the tables. */
enum {
    AREA_ACTIONS = 27,
    CARD_LIST_HANDLERS = 391,
    END_PHASE_PLAYER_EFFECTS = 5,
    AI_CHAIN_REPLY_RULES = 93,
    AI_EVENT_REPLY_CARDS = 202,
    AI_CLOSING_PLAY_CARDS = 87,
    AI_OPENING_PLAY_RULES = 67,
    AI_BATTLE_CARDS = 4,
    AI_NO_ATTACK_CARD_RULES = 5,
    AI_CARD_RULES = 276,
    AI_MAIN_PHASE_ONE_CARDS = 185,
    CATEGORY_0_EFFECTS = 812,
    CATEGORY_1_EFFECTS = 477,
    CATEGORY_2_EFFECTS = 193,
    PLAYER_STARTED_EFFECTS = 224
};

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

extern const AreaAction gOv002_AreaActions[AREA_ACTIONS];

/* Both list callers pass all three arguments and read the count from gOv002_CardList. */
typedef void CardListFunction(int player, int card, int arg);

typedef struct {
    unsigned int card;
    CardListFunction *function;
} CardListEntry;                    /* 8 bytes */

extern CardListEntry gOv002_CardListHandlers[CARD_LIST_HANDLERS];
int Ov002_FindCardListHandlerIndex(unsigned int key);

typedef struct {
    unsigned int id;
    unsigned int askPlayer;
} Ov002EndPhasePlayerEffect;

extern const Ov002EndPhasePlayerEffect gOv002_EndPhasePlayerEffects[END_PHASE_PLAYER_EFFECTS];
extern const unsigned short gOv002_SpiritCardIds[16];

extern const CardFunctionEntry gOv002_AiChainReplyRules[AI_CHAIN_REPLY_RULES];
extern const CardFunctionEntry gOv002_AiEventReplyCards[AI_EVENT_REPLY_CARDS];
extern const CardFunctionEntry gOv002_AiClosingPlayCards[AI_CLOSING_PLAY_CARDS];
extern const CardFunctionEntry gOv002_AiOpeningPlayRules[AI_OPENING_PLAY_RULES];
extern const CardFunctionEntry gOv002_AiBattleCards[AI_BATTLE_CARDS];
extern const CardFunctionEntry gOv002_AiNoAttackCardRules[AI_NO_ATTACK_CARD_RULES];
extern const CardFunctionEntry gOv002_AiCardRules[AI_CARD_RULES];
extern const CardFunctionEntry gOv002_AiMainPhaseOneCards[AI_MAIN_PHASE_ONE_CARDS];
extern const CardEffect gOv002_Category0Effects[CATEGORY_0_EFFECTS];
extern const CardEffect gOv002_Category1EffectRecords[CATEGORY_1_EFFECTS];
extern const CardEffect gOv002_Category2EffectRecords[CATEGORY_2_EFFECTS];
extern const CardEffect gOv002_PlayerStartedEffects[PLAYER_STARTED_EFFECTS];

#endif /* GAME_OV002_CARD_TABLES_H_ */
