#include "../game/ov002_effect_steps.h"

extern int Ov002_AskYesNo(int text);
extern void Ov002_AddTarget(Ov002Effect *effect, int player, int slot);
extern int Ov002_CountSlotsWhere(void *effect, int (*test)());
extern int Ov002_CountFittingSlotsOf(int effect, int player);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_FitsUnchosenSlot(void *, int, int);

int Ov002_ChooseOptionalDistinctTargets(Ov002Effect *effect) {
    int limit, message, other;
    int next;

    other = 0;
    switch (effect->id) {
    case MOBIUS_THE_FROST_MONARCH:
        limit = 2;
        message = MSG_DESTROY_SPELL_TRAP;
        next = 0x21;
        break;
    case 0x17ec:
        limit = 3;
        other = 1;
        message = MSG_ASK_RETURN_MONSTER;
        next = 0x75;
        break;
    }
    switch (EFFECTS.choiceState) {
    case 0:
        if (Ov002_CountFittingSlots(effect) == 0) {
            return 1;
        }
        if (other) {
            if (PLAYER_TYPE[effect->player] == COMPUTER_PLAYER) {
                DUEL.dialogResult = 1;
            } else {
                Ov002_AskYesNo(message);
            }
        } else {
            Ov002_ShowPrompt(effect->player, message);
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
            if (limit <= effect->unk7) {
                return 1;
            }
            EFFECTS.choiceState = 3;
            return 0;
        }
        EFFECTS.choiceState -= 2;
        return 0;
    case 3:
        if (PLAYER_TYPE[effect->player] == COMPUTER_PLAYER) {
            DUEL.dialogResult = Ov002_CountFittingSlotsOf((int)effect, 1 -
                    effect->player) > effect->unk7;
        } else {
            Ov002_AskYesNo(next);
        }
        EFFECTS.choiceState++;
        return 0;
    }
    return 0;
}
