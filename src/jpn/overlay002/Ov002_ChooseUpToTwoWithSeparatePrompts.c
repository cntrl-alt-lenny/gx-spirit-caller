#include "../game/ov002_effect_steps.h"
#include "../game/ov002_choose_targets.h"

/* Offers up to two targets, each with its own question, if an opposing effect took the card
 * from this player's hand. The computer always accepts. Without that, nothing is chosen. */
int Ov002_ChooseUpToTwoWithSeparatePrompts(Ov002Effect *effect) {
    switch (EFFECTS.choiceState) {
    case 0:
        if (effect->player != effect->handDeparture.sourcePlayer &&
                effect->player == effect->handDeparture.handPlayer &&
                Ov002_CountFittingSlots(effect)) {
            if (PLAYER_TYPE[effect->player] == COMPUTER_PLAYER) {
                DUEL.dialogResult = 1;
            } else {
                Ov002_AskYesNo(0x13a);
            }
            EFFECTS.choiceState++;
            return 0;
        }
        return 1;
    case 1:
    case 4:
        if (!DUEL.dialogResult) {
            return 1;
        }
        Ov002_StartSlotSelection(effect->player, effect->id, (int)Ov002_FitsUnchosenSlot);
        EFFECTS.choiceState++;
        return 0;
    case 2:
    case 5:
        if (Ov002_IsTargetPicked()) {
            Ov002_AddTarget(effect, DUEL.selectedPlayer, DUEL.selectedArea + DUEL.selectedIndex);
            /* The count includes the slots already chosen. choiceCount counts the stored targets. */
            if (Ov002_CountFittingSlots(effect) >= 2 && effect->choiceCount < 2) {
                EFFECTS.choiceState++;
                return 0;
            }
            return 1;
        }
        EFFECTS.choiceState -= 2;
        return 0;
    case 3:
        if (PLAYER_TYPE[effect->player] == COMPUTER_PLAYER) {
            DUEL.dialogResult = 1;
        } else {
            Ov002_AskYesNo(0x13b);
        }
        EFFECTS.choiceState++;
        return 0;
    default:
        return 0;
    }
}
