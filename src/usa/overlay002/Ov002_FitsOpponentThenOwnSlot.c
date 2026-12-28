#include "../game/ov002_effect_steps.h"

/* Slot filter that also goes by effect->unk7: 0 takes only the other side, 1 only the effect's own,
 * any other value both. */
int Ov002_FitsOpponentThenOwnSlot(Ov002Effect *effect, int player, int slot) {
    if (Ov002_EffectFitsSlot(effect, player, slot) == 0) {
        return 0;
    }
    switch (effect->unk7) {
    case 0: return player != effect->player;
    case 1: return player == effect->player;
    }
    return 1;
}
