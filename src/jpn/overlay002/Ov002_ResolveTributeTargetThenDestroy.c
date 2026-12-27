#include "../game/ov002_effect_steps.h"

extern int Ov002_FitsSlotDestroyOpposingMonsters(Ov002Effect *effect, int player, int targetSlot);
extern int Ov002_FitsSlotDestroyOpposingSpellTrapTarget(void *effect, int player, int slot);
extern int Ov002_EffectStillFitsSlot(int effect, int player, int slot);
extern int Ov002_TributeSlot(int, int, int);
extern int Ov002_CountSlotsWhere(void *effect, int (*test)());
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_DestroySlot(int, int, int);

int Ov002_ResolveTributeTargetThenDestroy(Ov002Effect *effect) {
    int callback;
    int limit;
    int message;

    switch (effect->id) {
    case ORDER_TO_CHARGE:
        callback = (int)Ov002_FitsSlotDestroyOpposingMonsters;
        message = MSG_DESTROY_OPPOSING_MONSTER;
        limit = 1;
        break;
    case ORDER_TO_SMASH:
        callback = (int)Ov002_FitsSlotDestroyOpposingSpellTrapTarget;
        message = 0x8e;
        limit = 2;
        break;
    }
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN: {
        unsigned int packed;
        int low, high;
        if (Ov002_IsTargetStillThere(effect, 0, 0) == 0) {
            break;
        }
        packed = Ov002_GetTargetSlot(effect, 0);
        low = packed & 0xff;
        high = ((u16)packed >> 8) & 0xff;
        if (Ov002_EffectStillFitsSlot((int)effect, low, high) == 0) {
            break;
        }
        if (Ov002_TributeSlot((int)effect, low, high) == 0) {
            break;
        }
        return Ov002_CountSlotsWhere(effect, callback) ? 0x7f : 0;
    }
    case 0x7f: {
        int r = Ov002_CountSlotsWhere(effect, callback);
        if (r == 0) {
            return 0;
        }
        func_ov002_021e2a4c();
        EFFECTS.targetIndex = 0;
        return 0x7e;
    }
    case 0x7e:
        if (EFFECTS.targetIndex == 0) {
            Ov002_ShowPrompt(effect->player, message);
        }
        Ov002_StartSlotSelection(effect->player, effect->id, callback);
        return 0x7d;
    case 0x7d:
        if (Ov002_IsTargetPicked()) {
            Ov002_DestroySlot((int)effect, DUEL.selectedPlayer, DUEL.selectedArea +
                    DUEL.selectedIndex);
            if (++EFFECTS.targetIndex < limit) {
                return 0x7e;
            }
            return 0x7c;
        }
        return EFFECTS.targetIndex ? 0x7c : 0x7e;
    case 0x7c:
        func_ov002_021e2b6c();
        return 0;
    }
    return 0;
}
