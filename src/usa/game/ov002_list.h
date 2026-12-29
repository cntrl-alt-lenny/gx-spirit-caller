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

extern Ov002CardList gOv002_CardList;
extern Ov002CardWord gOv002_CardListCards[];
extern u16 gOv002_CardListAreas[];
#define CARD_LIST gOv002_CardList
#define LIST_CARDS gOv002_CardListCards
#define LIST_AREAS gOv002_CardListAreas

int Ov002_CanMakeCardListLevelSum(int n, int target);
void Ov002_ListCardsForExactIdInHandOrDeck(int player, int unused, int card);
void Ov002_ListCardsForHeroFusionAndMaterials(int player, int unusedCard, int fusionId);
void Ov002_ListCardsForNamedHandOrDeckSummon(int player, int effectId, int filter);

#endif /* GAME_OV002_LIST_H_ */
