#include "../game/save.h"
#include "../game/ov002_rewards.h"

void Ov002_MarkDuelBonusSeen(int bonus) {
    unsigned int *seen;
    int word;

    if (bonus <= 7) {
        return;
    }
    seen = gSave.duelBonusSeenBits;
    word = bonus / 0x20;
    seen[word] = seen[word] | (1u << (bonus % 0x20));
}
