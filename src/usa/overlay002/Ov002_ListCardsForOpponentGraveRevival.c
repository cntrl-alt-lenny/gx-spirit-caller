#include "../game/ov002_effect_steps.h"

extern int Card_IsMonster(int id);
extern int func_ov002_021c3304(int player, int gravePlayer, int graveIndex);
extern char data_ov002_022cf0a0[];

void Ov002_ListCardsForOpponentGraveRevival(int player, int unusedEffectId, int unusedFilter) {
    unsigned int i;
    Ov002CardWord *slot;
    char *row;
    int other = 1 - player;
    i = 0;
    if (*(unsigned int *)(data_ov002_022cf0a0 + (other & 1) * (int)sizeof(Ov002Player)) <= i) {
        return;
    }
    row = ((char *)&DUEL) + (other & 1) * (int)sizeof(Ov002Player);
    slot = (Ov002CardWord *)(row + 0x418);
    do {
        if (Card_IsMonster(slot->id) != 0 && func_ov002_021c3304(player, other, i) != 0) {
            Ov002_AddToCardList(other, GRAVE, i);
        }
        i++;
        slot++;
    } while (i < *(unsigned int *)(row + 0x14));
}
