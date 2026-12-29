#include "../game/ov002_card_word.h"
#include "../game/ov002_duel.h"
#include "ov002_core.h"
#include "../game/ov002_effect.h"

int Ov002_FitsSlotOwnersSeal(Ov002Effect *effect, int player, int idx) {
    if (idx >= 5) {
        return 0;
    }
    char *rowptr = (char *)&gOv002_Duel + (player & 1) * 0x868;
    Ov002CardWord *w = (Ov002CardWord *)((rowptr + 0x30) + idx * 0x14);
    if (w->id == 0) {
        return 0;
    }
    if (player == w->player) {
        return 0;
    }
    if (Ov002_CanChangeControl(player, idx, effect->id) == 0) {
        return 0;
    }
    return Ov002_IsSlotUnaffectedByEffect(effect, player, idx) == 0;
}
