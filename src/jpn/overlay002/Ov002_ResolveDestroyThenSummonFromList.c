#include "../game/ov002_effect.h"
#include "game/ov002_choice_ids.h"
#include "../game/ov002_chain.h"
#include "../game/ov002_activation_summon.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_list_actions.h"
#include "../game/ov002_prompt.h"
#include "../game/ov002_slot_effects.h"
#include "../game/ov002_summon.h"

int Ov002_ResolveDestroyThenSummonFromList(Ov002Effect *effect, Ov002Effect *previous) {
    switch (EFFECTS.resolveResult) {
    case 0x80:
        if (Ov002_DestroySlots(effect, Ov002_GetFittingSlots(effect))) {
            return 0x7f;
        }
        return 0x64;
    case 0x7f:
        if (!Ov002_CanActivateSpecialSummonFromList(effect, previous)) {
            return 0x64;
        }
        Ov002_ShowPrompt(effect->player, MSG_LIST_TARGET);
        return 0x7e;
    case 0x7e:
        Ov002_OpenCardList(effect->player, LIST_CHOOSE_ONE, effect->id, 0);
        return 0x7d;
    case 0x7d:
        Ov002_StartSpecialSummonAskPosition(effect->player, Ov002_GetChosenListCard(), 1, 0);
        return 0x64;
    case 0x64:
        Ov002_QueueAddPlayerEffect(effect->player, effect->id, 1, 0);
        return 0;
    }
    return 0;
}
