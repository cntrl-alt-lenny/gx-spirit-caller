#include "../game/ov002_ai.h"

extern const Ov002AiRule data_ov002_022c99c0[];
extern int Card_IsMonster(unsigned int id);
extern int Ov002_AiTryReplyCard(int side, const Ov002AiRule *rule, Ov002Effect *previous);

int Ov002_AiTryMonsterReply(int player) {
    unsigned int i;

    for (i = 0; i < 276; i++) {
        if (Card_IsMonster(data_ov002_022c99c0[i].cardId)) {
            if (Ov002_AiTryReplyCard(player, &data_ov002_022c99c0[i], 0)) {
                return 1;
            }
        }
    }
    return 0;
}
