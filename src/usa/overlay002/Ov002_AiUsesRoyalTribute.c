#include "../game/ov002_ai.h"

extern char data_ov002_022cf098[];
extern int Ov002_CountMonstersInHand(int idx);

int Ov002_AiUsesRoyalTribute(Ov002Effect *effect) {
    int handCount = *(int *)(data_ov002_022cf098 + (effect->player & 1) * (int)sizeof(Ov002Player));

    if ((unsigned int)handCount < 3) {
        return 0;
    }
    return Ov002_CountMonstersInHand(effect->player) < 3;
}
