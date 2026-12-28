#include "../game/ov002_ai.h"

extern const unsigned short gOv002_AiAttackReplyCardIds[];
extern const unsigned short gOv002_AiDamageStepReplyCards[];
extern const Ov002AiRule gOv002_AiEventReplyCards[];
extern int Ov002_AiTestAttackDeclarationReply(Ov002Effect *effect, Ov002Effect *previous);
extern int Ov002_AiTestDamageStepReply(Ov002Effect *effect, Ov002Effect *previous);
extern int Ov002_AiTryReplyCard(int side, const Ov002AiRule *rule, Ov002Effect *previous);
extern int Ov002_AiTryMonsterReply(int player);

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
            for (i = 0; i < 61; i++) {
                rule.cardId = gOv002_AiAttackReplyCardIds[i];
                if (Ov002_AiTryReplyCard(player, &rule, previous)) {
                    return 1;
                }
            }
            break;
        case 20:
            rule.test = Ov002_AiTestDamageStepReply;
            for (i = 0; i < 23; i++) {
                rule.cardId = gOv002_AiDamageStepReplyCards[i];
                if (Ov002_AiTryReplyCard(player, &rule, previous)) {
                    return 1;
                }
            }
            break;
        }
    }
    entry = gOv002_AiEventReplyCards;
    for (i = 0; i < 202; i++, entry++) {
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
