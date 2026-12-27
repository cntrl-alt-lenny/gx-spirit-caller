#include "../game/ov002_effect_steps.h"

extern int Ov002_AiChooseEffectTarget(Ov002Effect *effect, Ov002Effect *previous, int policy);
extern void Ov002_AddTarget(Ov002Effect *effect, int player, int slot);
extern int Ov002_ChoosePlayerFieldTarget(Ov002Effect *self, int previous);

int Ov002_ChooseFieldTargetAndSaveId(Ov002Effect *effect, int previous) {
    int side, slot;
    int pair;

    switch (EFFECTS.choiceState) {
    case 0:
        if (Ov002_CountFittingSlots(effect) > 1) {
            if (PLAYER_TYPE[effect->player] == COMPUTER_PLAYER) {
                Ov002_AiChooseEffectTarget(effect, previous, 0);
                EFFECTS.choiceState = 2;
            } else {
                Ov002_ShowPrompt(effect->player, MSG_PICK_ONE);
                Ov002_StartSlotSelection(effect->player, effect->id, (int)Ov002_EffectFitsSlot);
                EFFECTS.choiceState++;
            }
        } else {
            for (side = 0; side < 2; side++) {
                for (slot = 0; slot <= LAST_MONSTER_SLOT; slot++) {
                    if (Ov002_EffectFitsSlot((int)effect, side, slot) != 0) {
                        Ov002_AddTarget(effect, side, slot);
                        EFFECTS.choiceState = 2;
                        return 0;
                    }
                }
            }
        }
        return 0;
    case 1:
        if (Ov002_ChoosePlayerFieldTarget(effect, previous) != 0) {
            EFFECTS.choiceState++;
        }
        return 0;
    case 2:
        pair = Ov002_GetTargetSlot(effect, 0);
        effect->targets[2] = Ov002_GetSlotCardId((u8)pair, (u8)((u16)pair >> 8));
        return 1;
    }
    return 0;
}
