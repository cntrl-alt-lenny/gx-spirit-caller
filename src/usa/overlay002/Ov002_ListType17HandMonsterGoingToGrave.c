#include "../game/ov002_effect_steps.h"

extern int Card_IsMonster(int id);
extern unsigned int Card_GetType(int id);
extern int Ov002_GoesToGrave(int copy);

void Ov002_ListType17HandMonsterGoingToGrave(int player, int unusedEffectId, int handIndex) {
    int offset = (player & 1) * (int)sizeof(Ov002Player);
    Ov002CardWord *row = ((Ov002Player *)(offset + (int)&DUEL))->hand;
    int id = row[handIndex].id;

    if (Card_IsMonster(id) == 0) {
        return;
    }
    if (Card_GetType(id) != 17) {
        return;
    }
    if (Ov002_GoesToGrave(COPY(row[handIndex])) == 0) {
        return;
    }
    Ov002_AddToCardList(player, HAND, handIndex);
}
