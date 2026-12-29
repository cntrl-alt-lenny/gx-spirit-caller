#include "../game/ov002_effect_steps.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_request.h"
#include "../game/ov002_start_effect.h"

int Ov002_StartOptionalLevelUp(Ov002Effect *effect, Ov002Effect *unusedPrevious) {
    switch (EFFECTS.startState) {
    case 0:
        if (effect->copy != SLOT(effect->player, effect->slot).card.index * 2 + SLOT(effect->player,
                effect->slot).card.player) {
            return -1;
        }
        if (PLAYER_TYPE[effect->player] == COMPUTER_PLAYER) {
            DUEL.dialogResult = Ov002_CountListableCards(effect->player, effect->id, 0) > 0;
        } else {
            if (Ov002_CountListableCards(effect->player, effect->id, 0) == 0) {
                Ov002_AskYesNoAboutCard(MSG_ASK_SEND, effect->copy);
            } else {
                Ov002_AskYesNoAboutCard(MSG_LEVEL_UP, effect->copy);
            }
        }
        ++EFFECTS.startState;
        return 0;
    case 1:
        if (DUEL.dialogResult) {
            Ov002_QueueCardActivation(effect->player, effect->slot, effect->copy);
            Ov002_SendSlotWithoutSourceId(effect, effect->player, effect->slot);
        } else {
            Ov002_RequestCardPrompt(1 - effect->player, EFFECT_KEY_DECLINED);
            ++EFFECTS.startState;
            return 0;
        }
        return 1;
    case 2:
        return -1;
    }
    return 1;
}
