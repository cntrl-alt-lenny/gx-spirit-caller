#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_resolve_moves.h"

int Ov002_ResolveDestroyBattleDefender(Ov002Effect *effect, Ov002Effect *unusedPrevious) {
    if (BATTLE.shortRoute != 0) {
        return 0;
    }
    Ov002_DestroySlot(effect, BATTLE.other, BATTLE.otherSlot);
    return 0;
}
