#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

extern int Ov002_DestroySlot(Ov002Effect *effect, int player, int slot);

int Ov002_ResolveDestroyDefenderWithFlagOverride(Ov002Effect *effect) {
    if (BATTLE.shortRoute != 0) {
        return 0;
    }
    if (BATTLE.revealedId != 0) {
        int targetPlayer = BATTLE.other;
        int targetSlot = BATTLE.otherSlot;
        char *base = gOv002_Duel_SlotActive + (targetPlayer & 1) * (int)sizeof(Ov002Player);
        u16 *addr = (u16 *)(base + targetSlot * 20);
        u16 saved = *addr;
        *addr = 0;
        Ov002_DestroySlot(effect, targetPlayer, targetSlot);
        {
            int player = BATTLE.other;
            int slot = BATTLE.otherSlot;
            ACTIVE(PLAYER_OFFSET(player), slot) = saved;
        }
    } else {
        int targetPlayer = BATTLE.other;
        int targetSlot = BATTLE.otherSlot;
        Ov002_DestroySlot(effect, targetPlayer, targetSlot);
    }
    return 0;
}
