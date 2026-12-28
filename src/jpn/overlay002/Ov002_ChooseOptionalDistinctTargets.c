#include "../game/ov002_effect_steps.h"

extern int Ov002_AskYesNo(int text);
extern int Ov002_CountSlotsWhere(Ov002Effect *effect, Ov002SlotTest test);
extern int Ov002_CountFittingSlotsOf(Ov002Effect *effect, int player);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_FitsUnchosenSlot(Ov002Effect *effect, int player, int slot);

/* Choose up to two or three different targets. Before each further one, ask whether to go on; the
 * computer goes on while the opponent has more fitting slots than were chosen (choiceCount). */
int Ov002_ChooseOptionalDistinctTargets(Ov002Effect *effect) {
    int limit, firstMessage, askFirst;
    int nextMessage;

    askFirst = 0;
    switch (effect->id) {
    case MOBIUS_THE_FROST_MONARCH:
        limit = 2;
        firstMessage = MSG_DESTROY_SPELL_TRAP;
        nextMessage = 0x21;
        break;
    case 0x17ec:
        limit = 3;
        askFirst = 1;
        firstMessage = MSG_ASK_RETURN_MONSTER;
        nextMessage = 0x75;
        break;
    }
    switch (EFFECTS.choiceState) {
    case 0:
        if (Ov002_CountFittingSlots(effect) == 0) {
            return 1;
        }
        if (askFirst) {
            if (PLAYER_TYPE[effect->player] == COMPUTER_PLAYER) {
                DUEL.dialogResult = 1;
            } else {
                Ov002_AskYesNo(firstMessage);
            }
        } else {
            Ov002_ShowPrompt(effect->player, firstMessage);
            DUEL.dialogResult = 1;
        }
        EFFECTS.choiceState++;
        return 0;
    case 1:
    case 4:
        if (DUEL.dialogResult == 0) {
            return 1;
        }
        Ov002_StartSlotSelection(effect->player, effect->id, (int)Ov002_FitsUnchosenSlot);
        EFFECTS.choiceState++;
        return 0;
    case 2:
    case 5:
        if (Ov002_IsTargetPicked() != 0) {
            Ov002_AddTarget(effect, DUEL.selectedPlayer, DUEL.selectedArea + DUEL.selectedIndex);
            if (Ov002_CountSlotsWhere(effect, Ov002_FitsUnchosenSlot) == 0) {
                return 1;
            }
            if (limit <= effect->choiceCount) {
                return 1;
            }
            EFFECTS.choiceState = 3;
            return 0;
        }
        EFFECTS.choiceState -= 2;
        return 0;
    case 3:
        if (PLAYER_TYPE[effect->player] == COMPUTER_PLAYER) {
            DUEL.dialogResult =
                    Ov002_CountFittingSlotsOf(effect, 1 - effect->player) > effect->choiceCount;
        } else {
            Ov002_AskYesNo(nextMessage);
        }
        EFFECTS.choiceState++;
        return 0;
    }
    return 0;
}
