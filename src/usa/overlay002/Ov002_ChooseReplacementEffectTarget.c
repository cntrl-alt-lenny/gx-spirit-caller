#include "../game/ov002_effect_steps.h"
#include "../game/card_data.h"
#include "../game/ov002_choose_targets.h"
#include "../game/ov002_dialog_text.h"

int Ov002_ChooseReplacementEffectTarget(Ov002Effect *effect, Ov002Effect *previous) {
    int callback;
    char buffer[256];

    switch (effect->id) {
    case FAIRYS_HAND_MIRROR:
        callback = (int)Ov002_FitsAlternateMonsterTarget;
        break;
    case SHIFT:
        callback = (int)Ov002_FitsSameSideAlternateMonster;
        break;
    case FIENDS_HAND_MIRROR:
        callback = (int)Ov002_FitsAlternateSpellOrTrap;
        break;
    }
    switch (EFFECTS.choiceState) {
    case 0:
        Ov002_FormatText(buffer, 0x8a, Card_GetName(previous->id));
        Ov002_ShowPrompt(effect->player, (int)buffer);
        EFFECTS.effect = previous;
        Ov002_StartSlotSelection(effect->player, effect->id, callback);
        EFFECTS.choiceState++;
        return 0;
    case 1:
        if (Ov002_IsTargetPicked()) {
            Ov002_AddTarget(effect, DUEL.selectedPlayer, DUEL.selectedArea + DUEL.selectedIndex);
            EFFECTS.choiceState++;
            return 0;
        } else {
            EFFECTS.choiceState--;
            return 0;
        }
    case 2:
        EFFECTS.effect = effect;
        return 1;
    }
    return 0;
}
