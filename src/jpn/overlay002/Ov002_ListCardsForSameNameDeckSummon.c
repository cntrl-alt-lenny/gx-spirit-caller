#include "../game/ov002_effect_steps.h"

extern int Card_IsMonster(int id);
extern int Card_HasSameName(unsigned int first, int second);
extern int Ov002_CanSpecialSummonCard(int, unsigned int);
extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);

void Ov002_ListCardsForSameNameDeckSummon(int player, int unusedEffectId, int filter) {
    unsigned int i = 0;
    unsigned int side = player & 1;
    unsigned int id;
    Ov002CardWord *p;

    if (DUEL.players[side].deckCount <= i) {
        return;
    }
    p = DUEL.players[side].deck;
    do {
        id = p->id;
        if (Card_IsMonster(id) != 0 && Card_HasSameName(id, filter) != 0 &&
                Ov002_CanSpecialSummonCard(player, id) != 0) {
            if (Ov002_SlotHasEffectValue(player, PLAYER_EFFECTS, PARASITE_PARACIDE, p->index * 2 +
                    p->player) == 0) {
                Ov002_AddToCardList(player, DECK, i);
            }
        }
        i++;
        p++;
    } while (i < DUEL.players[side].deckCount);
}
