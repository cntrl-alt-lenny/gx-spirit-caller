#include "../game/save.h"
#include "../game/ov002_rewards.h"

int Ov002_IsNewDuelBonus(int bonus) {
    if (bonus <= 7) {
        return 0;
    }
    if (bonus >= 0x70) {
        return 0;
    }
    return !(((unsigned)gSave.duelBonusSeenBits[bonus / 32] >> (bonus % 32)) & 1);
}
