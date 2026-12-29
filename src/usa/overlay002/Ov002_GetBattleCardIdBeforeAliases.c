#include "../game/ov002_duel.h"
#include "../game/ov002_effects.h"
#include "../game/ov002_slot_stats.h"

int Ov002_GetBattleCardIdBeforeAliases(Ov002Slot *p) {
    int v = p->card.id;
    switch (v) {
    case 0x1a74:
        v = Ov002_GetEffectValueFromSlot(p, v);
        if (v == -1 || Ov002_IsCardProhibited(v, -1) != 0) {
            return 0x1a74;
        }
        break;
    }
    return v;
}
