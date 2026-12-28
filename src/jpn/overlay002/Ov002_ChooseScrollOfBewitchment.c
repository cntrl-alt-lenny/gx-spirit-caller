#include "../game/ov002_effect_steps.h"

extern int Ov002_ChooseEquipTarget(Ov002Effect *effect, Ov002Effect *previous);
extern int Ov002_GetSlotAttribute(int player, int slot);
extern void Ov002_RequestAttribute(int player, int effectId, int count, int allowedAttributes);
extern void Ov002_AppendEffectChoice(Ov002Effect *effect, u16 value);
extern void Ov002_RequestCardPromptWithValue(int player, int effectId, int value);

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
