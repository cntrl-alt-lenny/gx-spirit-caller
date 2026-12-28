#include "../game/ov002_effect_steps.h"

extern void Ov002_AddTarget(Ov002Effect *effect, int player, int slot);
extern int Ov002_FitsTwoOwnThenOpponent(Ov002Effect *effect, int player, int slot);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_AiPickFittingMonsterExcept(Ov002Effect *effect, int player, int attackOrder,
        int defenceOrder, int skipSlot);

/* Two monsters of the player, then one of the opponent. */
int Ov002_ChooseTwoProngedAttack(Ov002Effect *effect) {
    int first, slot;

    if (PLAYER_TYPE[effect->player] == COMPUTER_PLAYER) {
        first = Ov002_AiPickFittingMonsterExcept(effect, effect->player, -1, -1, -1);
        if (first < 0) {
            return 1;
        }
        Ov002_AddTarget(effect, effect->player, first);
        slot = Ov002_AiPickFittingMonsterExcept(effect, effect->player, -1, -1, first);
        if (slot < 0) {
            return 1;
        }
        Ov002_AddTarget(effect, effect->player, slot);
        slot = Ov002_AiPickFittingMonsterExcept(effect, 1 - effect->player, 1, 0, -1);
        if (slot < 0) {
            return 1;
        }
        Ov002_AddTarget(effect, 1 - effect->player, slot);
        return 1;
    }
    switch (EFFECTS.choiceState) {
    case 0:
        Ov002_ShowPrompt(effect->player, 0x82);
        Ov002_StartSlotSelection(effect->player, effect->id, (int)Ov002_FitsTwoOwnThenOpponent);
        EFFECTS.choiceState++;
        return 0;
    case 2:
        Ov002_ShowPrompt(effect->player, 0x83);
        Ov002_StartSlotSelection(effect->player, effect->id, (int)Ov002_FitsTwoOwnThenOpponent);
        EFFECTS.choiceState++;
        return 0;
    case 4:
        Ov002_ShowPrompt(effect->player, 0x84);
        Ov002_StartSlotSelection(effect->player, effect->id, (int)Ov002_FitsTwoOwnThenOpponent);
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
