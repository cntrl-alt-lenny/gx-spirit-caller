#include "../game/ov002_field.h"
#include "../game/ov002_ai_targets.h"

extern unsigned short gOv002_AiExchangeCardPriority[];

int Ov002_AiFindExchangeCard(int opponentPlayer) {
    Ov002Player *opponent = &DUEL.players[opponentPlayer & 1];
    unsigned int priority = 0;
    unsigned int count = opponent->handCount;
    unsigned int index;

    for (; priority < 25; priority++) {
        for (index = 0; index < count; index++) {
            if (gOv002_AiExchangeCardPriority[priority] == opponent->hand[index].id) {
                return index;
            }
        }
    }
    return -1;
}
