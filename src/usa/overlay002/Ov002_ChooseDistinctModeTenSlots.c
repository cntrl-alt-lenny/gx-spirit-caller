#include "../game/ov002_effect_steps.h"
#include "../game/ov002_choose_targets.h"
#include "../game/ov002_dialog_text.h"

/* Choose two different slots. Even states start a selection, odd states wait for its answer. */
int Ov002_ChooseDistinctModeTenSlots(Ov002Effect *effect) {
    char prompt[256];

    switch (EFFECTS.choiceState) {
    case 0:
        if (Ov002_CountFittingSlots(effect) < 2) {
            return 1;
        }
        /* A small number in place of a format is a message number. */
        Ov002_FormatDialogNumber(prompt, (const char *)0xa1, 2);
        Ov002_ShowPrompt(effect->player, (int)prompt);
        /* Fall through. */
    case 2:
        Ov002_StartKind10SlotSelection(effect->player, effect->id, Ov002_FitsUnchosenSlot);
        EFFECTS.choiceState++;
        return 0;
    case 1:
    case 3:
        if (Ov002_IsTargetPicked() != 0) {
            Ov002_AddTarget(effect, DUEL.selectedPlayer, DUEL.selectedArea + DUEL.selectedIndex);
            EFFECTS.choiceState++;
            return 0;
        } else {
            EFFECTS.choiceState--;
            return 0;
        }
    default:
        return 1;
    }
}
