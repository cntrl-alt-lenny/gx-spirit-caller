#include "../game/ov002_effect_steps.h"
#include "../game/ov002_turn.h"

extern int Ov002_AiAnswerEffectPrompt(Ov002Effect *effect);
extern int Ov002_AskYesNoAboutCard(int question, int copy);
extern void Ov002_QueueLoseLifePointsAsCost(int player, int amount);

/* With more than 2000 life points, offers to pay 2000. targets[2] keeps the answer. */
int Ov002_StartOptionalPay2000(Ov002Effect *effect) {
    int player = effect->player ^ effect->swapPlayer;

    switch (EFFECTS.startState) {
    case 0:
        if (DUEL.players[player & 1].lifePoints <= 2000) {
            return 1;
        }
        if (PLAYER_TYPE[player] == COMPUTER_PLAYER) {
            TURN.dialogResult = Ov002_AiAnswerEffectPrompt(effect);
        } else {
            Ov002_AskYesNoAboutCard(MSG_ACTIVATE, effect->copy);
        }
        ++EFFECTS.startState;
        return 0;
    case 1:
        if (TURN.dialogResult != 0) {
            Ov002_QueueLoseLifePointsAsCost(player, 2000);
        }
        effect->targets[2] = TURN.dialogResult;
        return 1;
    }
    return 1;
}
