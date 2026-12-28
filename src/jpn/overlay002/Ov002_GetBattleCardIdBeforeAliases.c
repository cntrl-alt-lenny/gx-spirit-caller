#include "../game/ov002_duel.h"

extern int Ov002_GetEffectValueFromSlot(Ov002Slot *slot, int effectId);
extern int Ov002_IsCardProhibited(int cardId, int copy);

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
