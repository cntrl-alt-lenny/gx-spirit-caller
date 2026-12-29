#include "../game/ov002_effect_steps.h"
#include "../game/ov002_choose_targets.h"

/* Pick three targets: two of the opponent's, then one of the player's own. */
int Ov002_ChooseTwoOpposingAndOneOwn(Ov002Effect *effect) {
    switch (EFFECTS.choiceState) {
    case 0:
        if (Ov002_CountFittingSlotsOf(effect, 1 - effect->player) < 2) {
            return 0;
        }
        if (Ov002_CountFittingSlotsOf(effect, effect->player) < 1) {
            return 0;
        }
        Ov002_ShowPrompt(effect->player, 0x64);
        Ov002_StartSlotSelection(effect->player, effect->id, (int)Ov002_FitsTwoOpposingThenOwn);
        EFFECTS.choiceState++;
        return 0;
    case 2:
        Ov002_StartSlotSelection(effect->player, effect->id, (int)Ov002_FitsTwoOpposingThenOwn);
        EFFECTS.choiceState++;
        return 0;
    case 4:
        Ov002_ShowPrompt(effect->player, 0x7c);
        Ov002_StartSlotSelection(effect->player, effect->id, (int)Ov002_FitsTwoOpposingThenOwn);
        EFFECTS.choiceState++;
        return 0;
    case 1:
    case 3:
    case 5:
        if (Ov002_IsTargetPicked() != 0) {
            Ov002_AddTarget(effect, DUEL.selectedPlayer, DUEL.selectedArea + DUEL.selectedIndex);
            EFFECTS.choiceState++;
            return 0;
        }
        EFFECTS.choiceState--;
        return 0;
    }
    return 1;
}
