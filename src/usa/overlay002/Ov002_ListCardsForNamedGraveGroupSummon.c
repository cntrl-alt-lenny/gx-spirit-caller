#include "../game/ov002_effect_steps.h"

extern int Card_HasSameName(int first, int second);
extern int Ov002_CanSpecialSummonFromGrave(int player, int gravePlayer, int graveIndex);

void Ov002_ListCardsForNamedGraveGroupSummon(int player, int effectId, int unusedFilter) {
    unsigned int i;
    int match;
    Ov002CardWord *p;
    int area;

    switch (effectId) {
    case MOKEY_MOKEY_KING:
        match = MOKEY_MOKEY;
        break;
    case HYSTERIC_PARTY:
        match = HARPIE_LADY;
        break;
    }
    i = 0;
    if (i < DUEL.players[player & 1].graveCount) {
        area = GRAVE;
        p = DUEL.players[player & 1].grave;
        do {
            if (Card_HasSameName(p->id, match) != 0) {
                if (Ov002_CanSpecialSummonFromGrave(player, player, i) != 0) {
                    Ov002_AddToCardList(player, area, i);
                }
            }
            i++;
            p++;
        } while (i < DUEL.players[player & 1].graveCount);
    }
}
