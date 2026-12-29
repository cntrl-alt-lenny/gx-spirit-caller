#include "../game/ov002_effect_steps.h"
#include "../game/ov002_choose_targets.h"
#include "../game/ov002_request.h"

/* Chooses the monster to equip (no choice in category OFF_FIELD_TRIGGER), then an Attribute other
 * than the one it has. */
int Ov002_ChooseScrollOfBewitchment(Ov002Effect *effect, Ov002Effect *previous) {
    switch (EFFECTS.choiceState) {
    case 0:
    case 1:
        if (Ov002_ChooseEquipTarget(effect, previous) != 0) {
            EFFECTS.choiceState = 2;
        }
        return 0;
    case 2: {
        int target = Ov002_GetTargetSlot(effect, 0);
        int attribute = Ov002_GetSlotAttribute(target & 0xff, (u8)((u16)target >> 8));

        Ov002_RequestAttribute(effect->player, effect->id, 1, (1 << attribute) ^ 0xff);
        EFFECTS.choiceState++;
        return 0;
    }
    case 3: {
        u16 attribute = DUEL.replyValues[1];

        Ov002_AppendEffectChoice(effect, attribute);
        Ov002_RequestCardPromptWithValue(1 - effect->player, DNA_TRANSPLANT, attribute);
        EFFECTS.choiceState++;
        return 0;
    }
    default:
        return 1;
    }
}
