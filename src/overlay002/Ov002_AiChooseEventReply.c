#include "game/ov002_card_tables.h"
#include "game/ov002_values.h"
#include "game/ov002_ai.h"
#include "game/ov002_ai_event.h"
#include "game/ov002_prediction.h"

int Ov002_AiChooseEventReply(int player, Ov002Effect *previous) {
    Ov002AiRule rule;
    unsigned int i;
    const Ov002AiRule *entry;

    AI_STATE.player = player;
    if (EFFECTS.eventCount != 0) {
        switch (EFFECTS.events[0]) {
        case 18:
        case 19:
            rule.test = Ov002_AiTestAttackDeclarationReply;
            for (i = 0; i < AI_ATTACK_REPLY_CARDS; i++) {
                rule.cardId = gOv002_AiAttackReplyCardIds[i];
                if (Ov002_AiTryReplyCard(player, &rule, previous)) {
                    return 1;
                }
            }
            break;
        case 20:
            rule.test = Ov002_AiTestDamageStepReply;
            for (i = 0; i < AI_DAMAGE_STEP_REPLY_CARDS; i++) {
                rule.cardId = gOv002_AiDamageStepReplyCards[i];
                if (Ov002_AiTryReplyCard(player, &rule, previous)) {
                    return 1;
                }
            }
            break;
        }
    }
    entry = (const Ov002AiRule *)gOv002_AiEventReplyCards;
    for (i = 0; i < AI_EVENT_REPLY_CARDS; i++, entry++) {
        if (Ov002_AiTryReplyCard(player, entry, previous)) {
            return 1;
        }
    }
    if (previous == 0) {
        if (Ov002_AiTryMonsterReply(player)) {
            return 1;
        }
    }
    return 0;
}
