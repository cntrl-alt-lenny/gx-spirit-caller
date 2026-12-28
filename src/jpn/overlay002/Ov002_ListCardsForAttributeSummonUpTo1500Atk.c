#include "../game/ov002_effect_steps.h"

extern unsigned int Card_GetAttribute(int id);
extern int Card_GetAttackOrUnknown(int id);
extern int Card_IsMonster(int id);
extern int Ov002_CanSpecialSummonCard(int player, int cardId);
extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);

void Ov002_ListCardsForAttributeSummonUpTo1500Atk(int player, int effectId, int unusedFilter) {
    unsigned int i = 0;
    int id;
    Ov002CardWord *p;
    Ov002Player *base;

    if (DUEL.players[player & 1].deckCount > i) {
        base = &DUEL.players[player & 1];
        p = base->deck;
        do {
            id = p->id;
            if (Card_IsMonster(id) != 0 && Card_GetAttackOrUnknown(id) <= 0x5dc &&
                    Card_GetAttribute(id) == Card_GetAttribute(effectId) &&
                    Ov002_CanSpecialSummonCard(player, id) != 0 && Ov002_SlotHasEffectValue(player,
                            PLAYER_EFFECTS,
                    PARASITE_PARACIDE, COPY_AT(p)) == 0) {
                Ov002_AddToCardList(player, DECK, i);
            }
            i++;
            p++;
        } while (i < base->deckCount);
    }
}
