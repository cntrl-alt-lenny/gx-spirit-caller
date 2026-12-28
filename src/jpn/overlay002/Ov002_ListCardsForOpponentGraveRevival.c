#include "../game/ov002_effect_steps.h"

extern int Card_IsMonster(int id);
extern int Ov002_CanSpecialSummonFromGrave(int player, int gravePlayer, int graveIndex);
extern char gOv002_Duel_GraveCount[];

void Ov002_ListCardsForOpponentGraveRevival(int player, int unusedCard, int unusedArg) {
    u32 i;
    Ov002CardWord *graveCard;
    Ov002Player *row;
    int other = 1 - player;

    i = 0;
    if (*(u32 *)(gOv002_Duel_GraveCount + (other & 1) * (int)sizeof(Ov002Player)) <= i) {
        return;
    }
    row = (Ov002Player *)((char *)&DUEL + (other & 1) * (int)sizeof(Ov002Player));
    graveCard = row->grave;
    do {
        if (Card_IsMonster(graveCard->id) != 0 &&
                Ov002_CanSpecialSummonFromGrave(player, other, i) != 0) {
            Ov002_AddToCardList(other, GRAVE, i);
        }
        i++;
        graveCard++;
    } while (i < row->graveCount);
}
