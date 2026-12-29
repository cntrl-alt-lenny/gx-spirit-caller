#include "../game/ov002_effect_steps.h"
#include "../game/card_data.h"
#include "../game/card_text.h"
#include "../game/ov002_summon_rules.h"

extern int Card_GetAttackOrUnknown(int id);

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
