#include "../game/ov002_effect.h"
#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern int Ov002_CanSlotGoToGrave(int player, int index);
extern int Ov002_GetSlotLevel(int player, int slot);

int Ov002_FitsSlotSendWithinLevelTwelve(Ov002Effect *effect, int player, int slot) {
    Ov002CardWord *card;
    int level;

    if (effect->player != player) {
        return 0;
    }
    if (slot >= MONSTER_SLOTS) {
        return 0;
    }
    card = &gOv002_Duel.players[player & 1].slots[slot].card;
    if (card->id == 0) {
        return 0;
    }
    if (Ov002_CanSlotGoToGrave(player, slot) == 0) {
        return 0;
    }
    level = Ov002_GetSlotLevel(player, slot);
    if (level == 0) {
        return 0;
    }
    return (level + effect->targets[2]) < 13;
}
