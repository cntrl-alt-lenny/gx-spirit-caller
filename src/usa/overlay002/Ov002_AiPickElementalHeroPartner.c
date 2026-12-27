#include "../game/ov002_ai.h"
#include "../game/ov002_list.h"
#include "game/ov002_hero_index.h"
#include "game/ov002_decision_cards.h"

extern int Ov002_GetSlotCardId(int player, int slot);
extern int Card_IsFusionSubstitute(int card);
extern int Ov002_AiGetElementalHeroIndex(int cardId);
extern int Ov002_AiIsListCardSelected(int index);
extern int Ov002_AiFindUnselectedCardById(int cardId);

int Ov002_AiPickElementalHeroPartner(int player) {
    int owned[HERO_INDEX_COUNT], available[HERO_INDEX_COUNT];
    int substitutes = 0;
    int i, id;
    unsigned j;
    Ov002CardWord *entry;

    for (j = 0; j < HERO_INDEX_COUNT; j++) {
        available[j] = 0;
        owned[j] = 0;
    }
    for (i = 0; i <= LAST_MONSTER_SLOT; i++) {
        id = Ov002_GetSlotCardId(player, i);
        substitutes |= Card_IsFusionSubstitute(id);
        owned[Ov002_AiGetElementalHeroIndex(id)] = 1;
    }
    j = 0;
    if (j < DUEL.players[player & 1].handCount) {
        entry = DUEL.players[player & 1].hand;
        do {
            id = entry->id;
            substitutes += Card_IsFusionSubstitute(id);
            owned[Ov002_AiGetElementalHeroIndex(id)] = 1;
            j++;
            entry++;
        } while (j < DUEL.players[player & 1].handCount);
    }
    for (j = 0; j < CARD_LIST.count; j++) {
        if (Ov002_AiIsListCardSelected(j) == 0) {
            available[Ov002_AiGetElementalHeroIndex(LIST_CARDS[j].id)] = 1;
        }
    }
    if (substitutes && available[HERO_SPARKMAN]) {
        return Ov002_AiFindUnselectedCardById(ELEMENTAL_HERO_SPARKMAN);
    }
    if (substitutes + owned[HERO_WILDHEART] && available[HERO_BLADEDGE]) {
        return Ov002_AiFindUnselectedCardById(ELEMENTAL_HERO_BLADEDGE);
    }
    if (substitutes + owned[HERO_BLADEDGE] && available[HERO_WILDHEART]) {
        return Ov002_AiFindUnselectedCardById(ELEMENTAL_HERO_WILDHEART);
    }
    if (substitutes + owned[HERO_AVIAN] + owned[HERO_BUBBLEMAN] >= 2 && available[HERO_SPARKMAN]) {
        return Ov002_AiFindUnselectedCardById(ELEMENTAL_HERO_SPARKMAN);
    }
    if (substitutes + owned[HERO_SPARKMAN] + owned[HERO_BUBBLEMAN] >= 2 && available[HERO_AVIAN]) {
        return Ov002_AiFindUnselectedCardById(ELEMENTAL_HERO_AVIAN);
    }
    if (substitutes + owned[HERO_AVIAN] + owned[HERO_SPARKMAN] >= 2 && available[HERO_BUBBLEMAN]) {
        return Ov002_AiFindUnselectedCardById(ELEMENTAL_HERO_BUBBLEMAN);
    }
    if (substitutes + owned[HERO_BURSTINATRIX] && available[HERO_AVIAN]) {
        return Ov002_AiFindUnselectedCardById(ELEMENTAL_HERO_AVIAN);
    }
    if (substitutes + owned[HERO_AVIAN] && available[HERO_BURSTINATRIX]) {
        return Ov002_AiFindUnselectedCardById(ELEMENTAL_HERO_BURSTINATRIX);
    }
    if (substitutes + owned[HERO_CLAYMAN] && available[HERO_SPARKMAN]) {
        return Ov002_AiFindUnselectedCardById(ELEMENTAL_HERO_SPARKMAN);
    }
    if (substitutes + owned[HERO_SPARKMAN] && available[HERO_CLAYMAN]) {
        return Ov002_AiFindUnselectedCardById(ELEMENTAL_HERO_CLAYMAN);
    }
    return -1;
}
