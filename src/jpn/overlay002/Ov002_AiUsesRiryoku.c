#include "../game/ov002_ai.h"
#include "../game/ov002_attack.h"
#include "../game/ov002_field_counts.h"

int Ov002_AiUsesRiryoku(Ov002Effect *effect) {
    if (Ov002_CanStillEnterBattlePhase(effect->player)) {
        return Ov002_CountMonstersWithFilters(effect->player, 1, 1) > 0;
    }
    return 0;
}
