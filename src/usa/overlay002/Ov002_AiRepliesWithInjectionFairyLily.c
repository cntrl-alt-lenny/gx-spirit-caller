#include "../game/ov002_ai.h"
#include "../game/ov002_battle.h"

extern unsigned short data_ov002_022cf0c2[];

int Ov002_AiRepliesWithInjectionFairyLily(void) {
    int attacker = BATTLE.player;
    int opponent = BATTLE.other;

    if (attacker == opponent) {
        return 0;
    }
    {
        unsigned short attackerPosition = *(unsigned short *)((char *)data_ov002_022cf0c2 +
                (attacker & 1) * (int)sizeof(Ov002Player) + BATTLE.slot * 20);
        if (attackerPosition != 0) {
            return 0;
        }
    }
    {
        unsigned short targetPosition = *(unsigned short *)((char *)data_ov002_022cf0c2 +
                (opponent & 1) * (int)sizeof(Ov002Player) + BATTLE.otherSlot * 20);
        return targetPosition == 0;
    }
}
