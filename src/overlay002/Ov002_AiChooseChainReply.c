#include "game/ov002_card_tables.h"
#include "game/ov002_ai.h"
#include "game/card_text.h"
#include "game/ov002_ai_event.h"

int Ov002_AiChooseChainReply(int player, Ov002Effect *link) {
    unsigned int i;
    const Ov002AiRule *entry;

    AI_STATE.player = player;
    entry = (const Ov002AiRule *)gOv002_AiChainReplyRules;
    for (i = 0; i < AI_CHAIN_REPLY_RULES; i++, entry++) {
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
