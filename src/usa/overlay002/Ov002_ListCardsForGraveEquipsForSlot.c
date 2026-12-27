#include "../game/ov002_effect_steps.h"

extern unsigned int Card_GetIcon(int id);

void Ov002_ListCardsForGraveEquipsForSlot(int player, int unusedEffectId, int filter) {
    Ov002Effect equip;
    int *words = (int *)&equip;
    unsigned int i = 0;
    int id;

    words[0] = 0;
    words[1] = 0;
    words[2] = 0;
    words[3] = 0;
    words[4] = 0;
    words[5] = 0;
    equip.player = (u16)player;
    equip.slot = HAND;
    equip.category = 0;
    if (i < DUEL.players[player & 1].graveCount) {
        do {
            id = DUEL.players[player & 1].grave[i].id;
            if (Card_GetIcon(id) == 3) {
                equip.id = id;
                equip.copy = (u16)(DUEL.players[player & 1].grave[i].index * 2 +
                        DUEL.players[player & 1].grave[i].player);
                if (Ov002_MeetsEquipRules(&equip, player, filter) == 1) {
                    Ov002_AddToCardList(player, GRAVE, i);
                }
            }
            i++;
        } while (i < DUEL.players[player & 1].graveCount);
    }
}
