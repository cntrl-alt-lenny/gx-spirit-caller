#include "../game/ov002_effect_steps.h"

extern void Ov002_ShowPrompt(int player, int text);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_AddTarget(Ov002Effect *effect, int player, int slot);
extern int Ov002_CountFaceUpMonstersOfType(int player, int attr);
extern int Ov002_AskYesNo(int text);
extern int Ov002_FitsUnchosenSlot(Ov002Effect *effect, int player, int slot);

/* Pick one target. A second is offered when another slot fits and the player has a face-up
 * monster of type 15. */
int Ov002_ChooseOptionalSecondFieldTarget(Ov002Effect *effect) {
    switch (EFFECTS.choiceState) {
    case 0:
        if (Ov002_CountFittingSlots(effect) == 0) {
            return 1;
        }
        Ov002_ShowPrompt(effect->player, 0x6f);
        Ov002_StartSlotSelection(effect->player, effect->id, (int)Ov002_FitsUnchosenSlot);
        EFFECTS.choiceState++;
        return 0;
    case 1:
        if (Ov002_IsTargetPicked() != 0) {
            Ov002_AddTarget(effect, DUEL.selectedPlayer, DUEL.selectedArea + DUEL.selectedIndex);
            EFFECTS.choiceState++;
            return 0;
        } else {
            EFFECTS.choiceState--;
            return 0;
        }
    case 2:
        if (Ov002_CountFittingSlots(effect) <= 1) {
            return 1;
        }
        if (Ov002_CountFaceUpMonstersOfType(effect->player, 15) == 0) {
            return 1;
        }
        Ov002_AskYesNo(0x75);
        EFFECTS.choiceState++;
        return 0;
    case 3:
        if (DUEL.dialogResult == 0) {
            return 1;
        }
        Ov002_StartSlotSelection(effect->player, effect->id, (int)Ov002_FitsUnchosenSlot);
        EFFECTS.choiceState++;
        return 0;
    case 4:
        if (Ov002_IsTargetPicked() != 0) {
            Ov002_AddTarget(effect, DUEL.selectedPlayer, DUEL.selectedArea + DUEL.selectedIndex);
            return 1;
        } else {
            EFFECTS.choiceState -= 2;
            return 0;
        }
    }
    return 0;
}
