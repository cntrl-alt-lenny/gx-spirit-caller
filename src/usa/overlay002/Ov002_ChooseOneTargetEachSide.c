#include "../game/ov002_effect_steps.h"

extern int Ov002_CanActivateWithTargetsOnBothSides(void *effect, void *other);
extern void Ov002_AddTarget(Ov002Effect *effect, int player, int slot);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_AiPickFittingMonsterExcept(int effect, int player, int attackOrder,
        int defenceOrder, int skipSlot);
extern int Ov002_FitsOpponentThenOwnSlot(void *self, int, int);

int Ov002_ChooseOneTargetEachSide(Ov002Effect *effect, Ov002Effect *previous) {
    int first, second;
    int slot;

    switch (effect->id) {
    case MYSTIC_BOX:
        first = 0x94;
        second = 0x95;
        break;
    case AMAZONESS_SPELLCASTER:
        first = 0x64;
        second = 0x7c;
        break;
    case DIFFERENT_DIMENSION_GATE:
        first = 0x64;
        second = 0x7c;
        break;
    }
    switch (EFFECTS.choiceState) {
    case 0:
        if (Ov002_CanActivateWithTargetsOnBothSides(effect, previous) == 0) {
            return 1;
        }
        if (PLAYER_TYPE[effect->player] == COMPUTER_PLAYER) {
            slot = Ov002_AiPickFittingMonsterExcept((int)effect, 1 - effect->player, 1, 1, -1);
            if (slot < 0) {
                for (slot = 0; slot <= LAST_MONSTER_SLOT; slot++) {
                    if (Ov002_EffectFitsSlot((int)effect, 1 - effect->player, slot) != 0) {
                        break;
                    }
                }
            }
            Ov002_AddTarget(effect, 1 - effect->player, slot);
            slot = Ov002_AiPickFittingMonsterExcept((int)effect, effect->player, -1, -1, -1);
            if (slot < 0) {
                for (slot = 0; slot <= LAST_MONSTER_SLOT; slot++) {
                    if (Ov002_EffectFitsSlot((int)effect, effect->player, slot) != 0) {
                        break;
                    }
                }
            }
            Ov002_AddTarget(effect, effect->player, slot);
            return 1;
        }
        Ov002_ShowPrompt(effect->player, first);
        Ov002_StartSlotSelection(effect->player, effect->id, (int)Ov002_FitsOpponentThenOwnSlot);
        EFFECTS.choiceState++;
        return 0;
    case 2:
        Ov002_ShowPrompt(effect->player, second);
        Ov002_StartSlotSelection(effect->player, effect->id, (int)Ov002_FitsOpponentThenOwnSlot);
        EFFECTS.choiceState++;
        return 0;
    case 1:
    case 3:
        if (Ov002_IsTargetPicked() != 0) {
            Ov002_AddTarget(effect, DUEL.selectedPlayer, DUEL.selectedArea + DUEL.selectedIndex);
            EFFECTS.choiceState++;
            return 0;
        }
        EFFECTS.choiceState--;
        return 0;
    default:
        return 1;
    }
}
