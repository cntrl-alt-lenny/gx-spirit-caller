#include "../game/ov002_ai.h"
#include "../game/ov002_attack.h"
#include "../game/ov002_field_counts.h"

int Ov002_AiUsesCard5972(Ov002Effect *effect) {
    if (Ov002_CountSpellsAndTraps(1 - effect->player) < 2) {
        return 0;
    }
    return Ov002_CanStillEnterBattlePhase(effect->player) != 0;
}
