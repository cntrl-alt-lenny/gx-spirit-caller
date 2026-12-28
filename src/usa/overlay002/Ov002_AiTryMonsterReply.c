#include "../game/ov002_ai.h"

extern const Ov002AiRule gOv002_AiCardRules[];
extern int Card_IsMonster(int id);
extern int Ov002_AiTryReplyCard(int side, const Ov002AiRule *rule, Ov002Effect *previous);

int Ov002_AiTryMonsterReply(int player) {
    unsigned int i;

    for (i = 0; i < 276; i++) {
        if (Card_IsMonster(gOv002_AiCardRules[i].cardId)) {
            if (Ov002_AiTryReplyCard(player, &gOv002_AiCardRules[i], 0)) {
                return 1;
            }
        }
    }
    return 0;
}
