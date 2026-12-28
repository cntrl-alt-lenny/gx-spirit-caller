#include "../game/ov002_effect_steps.h"
#include "../game/ov002_turn.h"

extern void Ov002_AddTarget(Ov002Effect *effect, int player, int slot);
extern int Ov002_AiFindStrongestMonster(int viewer, int player, int exclude, int useAttack,
        int useDefence);
extern int Ov002_AskYesNo(int text);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_FitsUnchosenSlot(Ov002Effect *effect, int player, int slot);

/* Picks up to two monsters. The computer takes its own source card, if still there, and tries
 * the opponent's monsters that it rates strongest. One that does not fit still uses up a pick. A
 * player is asked for each pick. */
int Ov002_ChoosePenguinSoldier(Ov002Effect *effect) {
    switch (EFFECTS.choiceState) {
    case 0:
        if (Ov002_CountFittingSlots(effect) == 0) return 1;
        if (PLAYER_TYPE[effect->player] == COMPUTER_PLAYER) {
            int count = 0;
            int previous = -1;
            if (COPY(SLOT(effect->player, effect->slot).card) == effect->copy) {
                Ov002_AddTarget(effect, effect->player, effect->slot);
                count++;
            }
            for (; count < 2; count++) {
                previous = Ov002_AiFindStrongestMonster(effect->player, 1 - effect->player,
                        previous, 1, 1);
                if (previous > -1 &&
                        Ov002_EffectFitsSlot(effect, 1 - effect->player, previous) != 0)
                    Ov002_AddTarget(effect, 1 - effect->player, previous);
            }
            return 1;
        }
        Ov002_AskYesNo(0x73);
        EFFECTS.choiceState++;
        return 0;
    case 1:
        if (DUEL.dialogResult == 0) return 1;
        Ov002_StartSlotSelection(effect->player, effect->id, (int)Ov002_FitsUnchosenSlot);
        EFFECTS.choiceState++;
        return 0;
    case 2:
        if (Ov002_IsTargetPicked()) {
            Ov002_AddTarget(effect, DUEL.selectedPlayer,
                    DUEL.selectedArea + DUEL.selectedIndex);
            if (Ov002_CountFittingSlots(effect) == 1) return 1;
            EFFECTS.choiceState++;
            return 0;
        }
        EFFECTS.choiceState -= 2;
        return 0;
    case 3:
        Ov002_AskYesNo(0x75);
        EFFECTS.choiceState++;
        return 0;
    case 4:
        if (DUEL.dialogResult == 0) return 1;
        Ov002_StartSlotSelection(effect->player, effect->id, (int)Ov002_FitsUnchosenSlot);
        EFFECTS.choiceState++;
        return 0;
    case 5:
        if (Ov002_IsTargetPicked()) {
            Ov002_AddTarget(effect, DUEL.selectedPlayer,
                    DUEL.selectedArea + DUEL.selectedIndex);
            return 1;
        }
        EFFECTS.choiceState -= 2;
        return 0;
    }
    return 0;
}
