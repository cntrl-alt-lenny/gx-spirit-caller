#include "../game/ov002_card_tables.h"
#include "../game/ov002_ai.h"
#include "../game/card_text.h"
#include "../game/ov002_ai_event.h"

int Ov002_AiTryMonsterReply(int player) {
    unsigned int i;

    for (i = 0; i < 276; i++) {
        if (Card_IsMonster(gOv002_AiCardRules[i].card)) {
            if (Ov002_AiTryReplyCard(player, (const Ov002AiRule *)&gOv002_AiCardRules[i], 0)) {
                return 1;
            }
        }
    }
    return 0;
}
