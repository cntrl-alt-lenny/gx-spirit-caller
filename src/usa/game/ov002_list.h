#ifndef GAME_OV002_LIST_H_
#define GAME_OV002_LIST_H_

#include "game/ov002_choice_ids.h"
#include "ov002_turn.h"

/* The list can hold 256 entries. AddToCardList stops advancing the count at 255.
 * Each parallel halfword holds the area below the one-based selection order. */
typedef struct {
    int player;
    int mode;
    int chosen;
    u32 count;
    Ov002CardWord cards[LIST_CAPACITY];
    u16 areaAndOrder[LIST_CAPACITY];
} Ov002CardList;

extern Ov002CardList data_ov002_022cdb98;
extern Ov002CardWord data_ov002_022cdba8[];
extern u16 data_ov002_022cdfa8[];
#define CARD_LIST data_ov002_022cdb98
#define LIST_CARDS data_ov002_022cdba8
#define LIST_AREAS data_ov002_022cdfa8

#endif /* GAME_OV002_LIST_H_ */
