#include "../game/ov002_turn.h"
#include "../game/ov002_card_tables.h"

enum { DESTINY_HERO_DIAMOND_DUDE = 0x1a04 };

extern int Ov002_SlotHasCurrentTurnEffectValue(int player, int slot, int effectId, int value);
extern int Ov002_TriggerDestinyHeroDiamondDudeEffect(int player, int cardId, int copy);

void Ov002_RunAreaAction(int player, int area, int cardId, int copy) {
    unsigned i;

    if (area == GRAVE && Ov002_SlotHasCurrentTurnEffectValue(
                                 player, PLAYER_EFFECTS, DESTINY_HERO_DIAMOND_DUDE, copy) != 0) {
        Ov002_TriggerDestinyHeroDiamondDudeEffect(player, cardId, copy);
        return;
    }
    for (i = 0; i < 27; i++) {
        if (cardId == gOv002_AreaActions[i].card) {
            if (gOv002_AreaActions[i].run(player, cardId, copy) != 0) {
                return;
            }
        }
    }
}
