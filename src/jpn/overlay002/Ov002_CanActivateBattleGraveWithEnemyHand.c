#include "game/ov002_areas.h"
#include "ov002_core.h"
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_CanActivateMonsterToGraveByBattle(void *effect, int arg1);

int Ov002_CanActivateBattleGraveWithEnemyHand(struct Ov002Self *self, int arg1) {
    int b0 = self->b0;
    int off = ((1 - b0) & 1) * 0x868;
    int v = *(int *)(data_ov002_022cf098 + off);
    if (v == 0) return 0;
    if (Ov002_SlotHasEffect(b0, PLAYER_EFFECTS, 0x1846) == 0) {
        if (*(int *)(gOv002_Battle + 0x24) == 0) return 0;
    }
    return Ov002_CanActivateMonsterToGraveByBattle(self, arg1);
}
