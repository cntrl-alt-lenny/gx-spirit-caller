#include "../game/ov002_ai.h"
#include "../game/ov002_attack.h"
#include "../game/ov002_field_counts.h"

int Ov002_AiUsesFeatherShot(Ov002Effect *effect) {
    if (Ov002_CanStillEnterBattlePhase(effect->player) == 0) {
        return 0;
    }
    return Ov002_CountMonstersByPosition(effect->player, 1) >= 2;
}
