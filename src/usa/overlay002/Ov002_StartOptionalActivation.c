#include "../game/ov002_effect_steps.h"

extern int Ov002_IsTriggerEventMissing(Ov002Effect *self);
extern int Ov002_AiAnswerEffectPrompt(Ov002Effect *effect);
extern int Ov002_AskYesNoAboutCard(int question, int copy);
extern void Ov002_RequestCardPrompt(int player, int effectId);
extern void Ov002_QueueCardActivation(int player, int area, int copy);

/* A declined activation can show a prompt to the other player before the link is dropped. */
int Ov002_StartOptionalActivation(Ov002Effect *effect, Ov002Effect *previous) {
    int player = effect->player ^ effect->swapPlayer;

    switch (EFFECTS.startState) {
    case 0:
        if (Ov002_IsTriggerEventMissing(effect)) {
            Ov002_ShowPrompt(player, MSG_MISSED_TIMING);
            return -1;
        }
        if (!Ov002_CanActivateEffect(effect, previous)) {
            return -1;
        }
        if (PLAYER_TYPE[player] == COMPUTER_PLAYER) {
            DUEL.dialogResult = Ov002_AiAnswerEffectPrompt(effect);
        } else {
            int messageId = MSG_ACTIVATE;
            switch (effect->id) {
            case AXE_OF_DESPAIR:
                messageId = MSG_OFFER_TO_RETURN;
                break;
            case HORN_OF_LIGHT:
                messageId = MSG_PAY_TO_RETURN;
                break;
            case MALEVOLENT_NUZZLER:
                messageId = MSG_PAY_TO_RETURN;
                break;
            case CHIMERA_THE_FLYING_MYTHICAL_BEAST:
                messageId = MSG_ASK_SPECIAL_SUMMON;
                break;
            case FOREST_GUARD_GREEN_BABOON:
                messageId = effect->slot == GRAVE ? MSG_ACTIVATE_IN_GRAVE :
                        MSG_ACTIVATE_FROM_HAND;
                break;
            }
            Ov002_AskYesNoAboutCard(messageId, effect->copy);
        }
        ++EFFECTS.startState;
        return 0;
    case 1:
        if (DUEL.dialogResult == 0) {
            switch (effect->id) {
            case 0x1445:
            case 0x17c9:
            case WATAPON:
            case FOREST_GUARD_GREEN_BABOON:
            case 0x190a:
            case 0x197d:
            case 0x1a28:
                break;
            default:
                Ov002_RequestCardPrompt(1 - player, EFFECT_KEY_DECLINED);
                break;
            }
            ++EFFECTS.startState;
            return 0;
        }
        Ov002_QueueCardActivation(effect->player, effect->slot, effect->copy);
        return 1;
    case 2:
        return -1;
    }
    return 1;
}
