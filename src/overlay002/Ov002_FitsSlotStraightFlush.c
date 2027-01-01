#include "game/ov002_duel.h"
#include "ov002_core.h"
#include "game/ov002_effect.h"

/* An opposing card in the five Spell and Trap zones that the effect can destroy. */
int Ov002_FitsSlotStraightFlush(Ov002Effect *effect, int player, int slot) {
    if (player == effect->player) {
        return 0;
    }
    if (slot < 5) {
        return 0;
    }
    if (slot >= 10) {
        return 0;
    }
    {
        char *row = (char *)&gOv002_Duel + (player & 1) * 0x868;
        Ov002CardWord *card = (Ov002CardWord *)(slot * 20 + row + 0x30);
        if (card->id == 0) {
            return 0;
        }
    }
    return Ov002_CanEffectDestroySlot(effect, player, slot, 0) != 0;
}
