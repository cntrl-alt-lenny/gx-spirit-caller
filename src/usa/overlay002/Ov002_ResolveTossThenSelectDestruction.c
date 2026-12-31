#include "game/ov002_choice_ids.h"
#include "../game/ov002_chain.h"
#include "../game/ov002_events.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_prompt.h"
#include "../game/ov002_request.h"
#include "../game/ov002_target_monster.h"

int Ov002_ResolveTossThenSelectDestruction(Ov002Effect *effect) {
    switch (EFFECTS.resolveResult) {
    case 0x80:
        Ov002_RequestCoinToss(effect->player, effect->slot, 3, 1);
        return 0x7f;
    case 0x7f:
        if (DUEL.replyValues[1] == 0) {
            return 0;
        }
        if (Ov002_CountSlotsWhere(effect, (Ov002SlotTest)Ov002_FitsSlotDestroyAllMonsters) == 0) {
            return 0;
        }
        Ov002_BeginEventGroup();
        EFFECTS.targetIndex = 0;
        return 0x7e;
    case 0x7e:
        if (Ov002_CountSlotsWhere(effect, (Ov002SlotTest)Ov002_FitsSlotDestroyAllMonsters) == 0) {
            return 0x7c;
        }
        if (EFFECTS.targetIndex == 0) {
            Ov002_ShowPrompt(effect->player, MSG_DESTROY_MONSTER);
        }
        Ov002_StartSlotSelection(effect->player, effect->id, (int)Ov002_FitsSlotDestroyAllMonsters);
        return 0x7d;
    case 0x7d:
        if (Ov002_IsTargetPicked() != 0) {
            Ov002_DestroySlot(effect, DUEL.selectedPlayer, DUEL.selectedArea + DUEL.selectedIndex);
            EFFECTS.targetIndex++;
            if (EFFECTS.targetIndex < DUEL.replyValues[1]) {
                return 0x7e;
            } else {
                return 0x7c;
            }
        }
        return 0x7e;
    case 0x7c:
        Ov002_EndEventGroup();
        return 0;
    }
    return 0;
}
