#include "../game/ov002_effect_steps.h"

extern int Card_IsMonster(int id);
extern int Card_GetAttackOrUnknown(int id);
extern unsigned int Card_GetType(int id);
extern int Ov002_CanSpecialSummonCard(int player, int cardId);
extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);

void Ov002_ListCardsForTypeSummonUpTo1500Atk(int player, int effectId, int unusedFilter) {
    unsigned int i = 0;
    int id;
    Ov002CardWord *p;
    Ov002Player *s;

    if (i < DUEL.players[player & 1].deckCount) {
        s = &DUEL.players[player & 1];
        p = s->deck;
        do {
            id = p->id;
            if (Card_IsMonster(id) != 0 && Card_GetAttackOrUnknown(id) <= 0x5dc &&
                    Card_GetType(id) == Card_GetType(effectId) && Ov002_CanSpecialSummonCard(player,
                    id) != 0 && Ov002_SlotHasEffectValue(player, PLAYER_EFFECTS, PARASITE_PARACIDE,
                            p->index *
                    2 + p->player) == 0) {
                Ov002_AddToCardList(player, DECK, i);
            }
            i++;
            p++;
        } while (i < s->deckCount);
    }
}
