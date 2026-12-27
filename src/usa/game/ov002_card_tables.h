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

/* Both list callers pass all three arguments and read the count from data_ov002_022cdb98. */
typedef void CardListFunction(int player, int card, int arg);

typedef struct {
    unsigned int card;
    CardListFunction *function;
} CardListEntry;                    /* 8 bytes */

extern CardListEntry data_ov002_022cac34[391];
int Ov002_FindCardListHandlerIndex(unsigned int key);

#endif /* GAME_OV002_CARD_TABLES_H_ */
