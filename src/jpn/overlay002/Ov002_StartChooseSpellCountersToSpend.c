#include "../game/ov002_effect_steps.h"
#include "../game/ov002_costs.h"
#include "../game/ov002_counters.h"
#include "../game/ov002_dialog_text.h"
#include "../game/ov002_queue.h"

int Ov002_StartChooseSpellCountersToSpend(Ov002Effect *effect) {
    char buf[256];

    if (effect->event == EVENT_USE_SPELL_TRAP_TABLE) {
        return 1;
    }
    switch (EFFECTS.startState) {
    case 0:
        Ov002_FormatDialogNumber(buf, (const char *)0x11c, Ov002_GetSpellCounterCost(effect));
        Ov002_ShowPrompt(effect->player, (int)buf);
        effect->targets[2] = Ov002_GetSpellCounterCost(effect);
        EFFECTS.startState++;
        return 0;
    case 1:
        Ov002_StartKind10SlotSelection(effect->player, effect->id, Ov002_IsOwnSpellCounterSource);
        EFFECTS.startState++;
        return 0;
    case 2:
        if (Ov002_IsTargetPicked()) {
            Ov002_QueueChangeCappedCounters(DUEL.selectedPlayer, DUEL.selectedArea + DUEL.selectedIndex, -1);
            effect->targets[2]--;
            if (effect->targets[2] == 0) {
                return 1;
            }
        }
        EFFECTS.startState--;
        return 0;
    }
    return 0;
}
