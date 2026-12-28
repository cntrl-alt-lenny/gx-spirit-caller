#include "../game/ov002_battle.h"
#include "../game/ov002_effect_steps.h"

extern char gOv002_Duel_GraveCount[];
extern int Card_IsMonster(int id);
extern int Card_IsInSet1961(int card);

/* The monsters of Card_IsInSet1961 in the player's graveyard. */
void Ov002_ListGraveSet1961Monsters(int player, int unusedEffectId, int unusedFilter) {
    int side = player & 1;
    u32 i = 0;
    u32 graveCount = *(u32 *)(gOv002_Duel_GraveCount + side * (int)sizeof(Ov002Player));

    if (graveCount > i) {
        Ov002CardWord *card = DUEL.players[side].grave;
        Ov002Player *row = &DUEL.players[side];
        do {
            int id = card->id;
            if (Card_IsMonster(id) != 0 && Card_IsInSet1961(id) != 0) {
                Ov002_AddToCardList(player, GRAVE, i);
            }
            i++;
            card++;
        } while (i < row->graveCount);
    }
}
