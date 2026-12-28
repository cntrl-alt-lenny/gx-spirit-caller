#include "../game/ov002_effect_steps.h"

extern int Ov002_IsSummonTypeAndAttributeAllowed(int player, int cardId);

void Ov002_ListCardsForPairedExtraDeckSummon(int player, int effectId, int unusedFilter) {
    int other;
    unsigned int idx;
    Ov002Player *base;
    Ov002CardWord *row;

    switch (effectId) {
    case 0x1507:
        other = 0x1508;
        break;
    case 0x1508:
        other = 0x1507;
        break;
    }
    idx = 0;
    if (DUEL.players[player & 1].extraCount > idx) {
        row = DUEL.players[player & 1].extra;
        base = &DUEL.players[player & 1];
        do {
            if (row->id == other) {
                if (Ov002_IsSummonTypeAndAttributeAllowed(player, other) != 0) {
                    Ov002_AddToCardList(player, EXTRA_DECK, idx);
                }
            }
            idx++;
            row++;
        } while (idx < base->extraCount);
    }
}
