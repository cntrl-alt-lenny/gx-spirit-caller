#include "../game/ov002_ai.h"
#include "../game/ov002_attack.h"
#include "../game/ov002_field_counts.h"

int Ov002_AiUsesDarkScorpionCombination(Ov002Effect *effect) {
    if (Ov002_CountMonsters(1 - effect->player) == 0) {
        return 0;
    }
    return Ov002_CanStillEnterBattlePhase(effect->player) != 0;
}
