#include "../game/ov002_ai_state.h"
#include "game/ov002_ai_cards.h"
#include "../game/ov002_turn.h"
#include "../game/ov002_ai_targets.h"
#include "../game/ov002_prompt.h"

enum { REASONING = 0x159a };

int Ov002_RunNumberRequest(int player, int effectId, int amount) {
    int maximum;
    int aiLimit;
    int spendableLP;
    switch (DUEL.requestState) {
    case 0:
        DUEL.requestState++;
        return 0;
    case 1:
        switch (effectId) {
        case BARK_OF_DARK_RULER:
            if (PLAYER_TYPE[player] == COMPUTER_PLAYER) {
                DUEL.dialogResult = amount;
            } else {
                Ov002_AskForNumber(0x12d, 0x12f, 1, amount);
            }
            break;
        case REASONING:
            if (PLAYER_TYPE[player] == COMPUTER_PLAYER) {
                DUEL.dialogResult = Ov002_Random(4) + 4;
            } else {
                Ov002_AskForNumber(0x118, 0x130, 1, 12);
            }
            break;
        case WALL_OF_REVEALING_LIGHT:
            spendableLP = DUEL.players[player & 1].lifePoints - 1;
            if (spendableLP > 0xffff) {
                spendableLP = 0xffff;
            }
            maximum = spendableLP / 1000;
            if (PLAYER_TYPE[player] == COMPUTER_PLAYER) {
                gOv002_AiState.player = player;
                aiLimit = (Ov002_AiGetHighestEligibleAttack(1 - player, -1, 0) + 999) / 1000;
                if (aiLimit <= 3) {
                    aiLimit = 3;
                }
                if (maximum >= aiLimit) {
                    maximum = aiLimit;
                }
                DUEL.dialogResult = maximum;
            } else {
                Ov002_AskForNumber(0x12d, 0x12e, 1, maximum);
            }
            break;
        }
        DUEL.requestState++;
        return 0;
    default:
        DUEL.replyValues[0] = DUEL.dialogResult;
        return 1;
    }
}
