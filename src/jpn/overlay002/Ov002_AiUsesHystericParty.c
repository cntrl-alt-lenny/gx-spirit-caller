#include "../game/ov002_ai.h"

extern int Ov002_CountListableCards(unsigned int player, unsigned short card, int filter);
extern int Ov002_AiCanPayDiscard(Ov002Effect *effect, Ov002Effect *previous);

int Ov002_AiUsesHystericParty(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_CountListableCards(effect->player, effect->id, 0) < 2) {
        return 0;
    }
    return Ov002_AiCanPayDiscard(effect, previous);
}
