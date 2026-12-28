#include "../game/ov002_ai.h"

extern const Ov002AiRule gOv002_AiChainReplyRules[93];
extern int Ov002_AiTryReplyCard(int side, const Ov002AiRule *rule, Ov002Effect *previous);
extern int Card_IsMonster(int id);
extern int Ov002_AiChooseEventReply(int player, Ov002Effect *previous);

int Ov002_AiChooseChainReply(int player, Ov002Effect *link) {
    unsigned int i;
    const Ov002AiRule *entry;

    AI_STATE.player = player;
    entry = gOv002_AiChainReplyRules;
    for (i = 0; i < 93; i++, entry++) {
        if (Ov002_AiTryReplyCard(player, entry, link) != 0) {
            return 1;
        }
    }
    if (player == (int)(link->player ^ link->swapPlayer) && Card_IsMonster(link->id) == 0 &&
            link->id != FAIRY_BOX) {
        return 0;
    }
    return Ov002_AiChooseEventReply(player, link);
}
