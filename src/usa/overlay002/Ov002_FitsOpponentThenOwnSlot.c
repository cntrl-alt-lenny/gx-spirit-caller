#include "../game/ov002_effect_steps.h"
#include "../game/ov002_choose_targets.h"

/* Opposing slots first, then own slots. Later choices may use either side. */
int Ov002_FitsOpponentThenOwnSlot(Ov002Effect *effect, int player, int slot) {
    if (Ov002_EffectFitsSlot(effect, player, slot) == 0) {
        return 0;
    }
    switch (effect->choiceCount) {
    case 0: return player != effect->player;
    case 1: return player == effect->player;
    }
    return 1;
}
