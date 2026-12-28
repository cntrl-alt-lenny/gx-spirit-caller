#include "../game/ov002_ai.h"

extern int Ov002_CountMonsters(int player);
extern int Ov002_AiRateLifeGain(int player);

int Ov002_AiRepliesWithGiftOfTheMysticalElf(Ov002Effect *effect) {
    int n = Ov002_CountMonsters(1 - effect->player);

    n = n + Ov002_CountMonsters(effect->player);
    if (n <= 2) {
        return 0;
    }
    return Ov002_AiRateLifeGain(effect->player);
}
