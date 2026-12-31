#include "../game/ov002_effect_steps.h"
#include "../game/ov002_ai_targets.h"
#include "../game/ov002_choose_targets.h"

/* Use the same selection rule for all equips. Category 2 skips this choice. */
int Ov002_ChooseEquipTarget(Ov002Effect *effect, Ov002Effect *previous) {
    if (effect->category == OFF_FIELD_TRIGGER) {
        return 1;
    }
    if (PLAYER_TYPE[effect->player] == COMPUTER_PLAYER) {
        return Ov002_AiChooseEffectTarget(effect, previous, EFFECT_KEY_EQUIP_TARGET);
    }
    if (EFFECTS.choiceState == 0) {
        if (Ov002_CountFittingSlots(effect) == 0) {
            return 1;
        }
        Ov002_ShowPrompt(effect->player, MSG_EQUIP_TARGET);
        Ov002_StartSlotSelection(
                effect->player, EFFECT_KEY_EQUIP_TARGET, (int)Ov002_EffectFitsSlot);
        EFFECTS.choiceState++;
        return 0;
    }
    return Ov002_ChoosePlayerFieldTarget(effect, previous);
}
