#include "../game/ov002_effect_steps.h"

extern int Card_IsMonster(int id);
extern int Ov002_CardHasAttribute(int a, int b);

void Ov002_ListCardsForLightOrDarkGraveCost(int player, int unusedEffectId, int filter) {
    int side = player & 1;
    unsigned int idx = 0;
    unsigned int count = DUEL.players[side].graveCount;

    if (count > idx) {
        int id;
        Ov002CardWord *row = DUEL.players[side].grave;
        Ov002Player *base = &DUEL.players[side];
        do {
            id = row->id;
            if (Card_IsMonster(id) != 0) {
                if (Ov002_CardHasAttribute(id, filter ? 2 : 1) != 0) {
                    Ov002_AddToCardList(player, GRAVE, idx);
                }
            }
            idx++;
            row++;
        } while (idx < base->graveCount);
    }
}
