#include "../game/ov002_effect_steps.h"

enum { MSG_FIRST_MONSTER = 0x92, MSG_SECOND_MONSTER = 0x93 };

extern int Ov002_AiChooseEffectTarget(Ov002Effect *effect, Ov002Effect *previous, int policy);
extern int Ov002_FitsUnchosenSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_AddTarget(Ov002Effect *effect, int player, int slot);

/* Choose two different monsters. The computer picks its first one directly and then goes on with
 * the second question. */
int Ov002_ChooseRiryoku(Ov002Effect *effect, Ov002Effect *previous) {
    switch (EFFECTS.choiceState) {
    case 0:
        if (Ov002_CountFittingSlots(effect) < 2) {
            return 1;
        }
        Ov002_ShowPrompt(effect->player, MSG_FIRST_MONSTER);
        if (PLAYER_TYPE[effect->player] == COMPUTER_PLAYER) {
            Ov002_AiChooseEffectTarget(effect, previous, effect->id);
            EFFECTS.choiceState += 2;
            return 0;
        }
        Ov002_StartSlotSelection(effect->player, effect->id, (int)Ov002_FitsUnchosenSlot);
        EFFECTS.choiceState++;
        return 0;
    case 2:
        Ov002_ShowPrompt(effect->player, MSG_SECOND_MONSTER);
        Ov002_StartSlotSelection(effect->player, effect->id, (int)Ov002_FitsUnchosenSlot);
        EFFECTS.choiceState++;
        return 0;
    case 1:
    case 3:
        if (Ov002_IsTargetPicked() != 0) {
            Ov002_AddTarget(effect, TURN.selectedPlayer, TURN.selectedArea + TURN.selectedIndex);
            EFFECTS.choiceState++;
            return 0;
        }
        EFFECTS.choiceState--;
        return 0;
    default:
        return 1;
    }
}
