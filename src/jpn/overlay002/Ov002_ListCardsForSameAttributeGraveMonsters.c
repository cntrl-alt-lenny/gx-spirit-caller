#include "../game/ov002_effect_steps.h"

extern unsigned int Card_GetAttribute(int id);
extern int Card_IsMonster(int id);
extern int Ov002_CardHasAttribute(int a, int b);

void Ov002_ListCardsForSameAttributeGraveMonsters(int player, int effectId, int unusedFilter) {
    int idx = 0;
    Ov002CardWord *row;
    Ov002Player *base;
    int side = player & 1;

    if (DUEL.players[side].graveCount <= idx) {
        return;
    }
    {
        base = &DUEL.players[side];
        row = DUEL.players[side].grave;
        do {
            unsigned int id = row->id;
            unsigned int attr;
            if (Card_IsMonster(id) != 0) {
                attr = Card_GetAttribute(effectId);
                if (Ov002_CardHasAttribute(id, attr) != 0) {
                    Ov002_AddToCardList(player, GRAVE, idx);
                }
            }
            idx++;
            row++;
        } while (idx < base->graveCount);
    }
}
