#include "../game/ov002_effect_steps.h"
#include "../game/ov002_ai_event.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_start_effect.h"

int Ov002_StartOfferEffectAndApplyCost(Ov002Effect *effect, Ov002Effect *previous) {
    switch (EFFECTS.startState) {
    case 0:
        if (effect->category == 0) {
            if (Ov002_RunCanActivateTest(effect, previous) == 2) {
                if (effect->id == ROYAL_OPPRESSION && previous == 0) {
                    DUEL.dialogResult = 1;
                } else if (PLAYER_TYPE[effect->player] == COMPUTER_PLAYER) {
                    DUEL.dialogResult = Ov002_AiAnswerEffectPrompt(effect);
                } else if (effect->id == MACRO_COSMOS) {
                    Ov002_AskYesNo(MSG_ASK_SPECIAL_SUMMON);
                } else {
                    Ov002_AskYesNo(MSG_USE_NOW);
                }
                EFFECTS.startState++;
                return 0;
            } else {
                DUEL.dialogResult = 0;
            }
        } else {
            DUEL.dialogResult = 1;
        }
        EFFECTS.startState++;
        return 0;
    case 1:
        effect->targets[2] = DUEL.dialogResult;
        if (DUEL.dialogResult == 0) {
            return 1;
        }
        switch (effect->id) {
        case ULTIMATE_OFFERING:
        case SOUL_DEMOLITION:
            Ov002_QueueLoseLifePointsAsCost(effect->player ^ effect->swapPlayer, 500);
            break;
        case ROYAL_OPPRESSION:
            Ov002_QueueLoseLifePointsAsCost(effect->player ^ effect->swapPlayer, 800);
            break;
        case THE_DRAGONS_BEAD:
            return Ov002_StartDiscardCost(effect, previous);
        case PITCH_BLACK_POWER_STONE:
            return Ov002_StartMarkOncePerTurn(effect, previous);
        }
        return 1;
    }
    return 1;
}
