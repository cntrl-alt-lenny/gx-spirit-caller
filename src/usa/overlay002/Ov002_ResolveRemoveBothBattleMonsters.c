#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

extern int Ov002_QueueRemoveFromPlayInBattleBuffer(Ov002Effect *effect, int combatant, int flags);
extern int Ov002_RemoveSlotFromPlay(Ov002Effect *effect, int player, int slot, int flags);

int Ov002_ResolveRemoveBothBattleMonsters(Ov002Effect *effect) {
    int i;

    for (i = 0; i < 2; i++) {
        Ov002BattleCard *p = &gOv002_BattleSides[DUEL.turnPlayer ^ i];
        if (p->destroy != 0) {
            Ov002_QueueRemoveFromPlayInBattleBuffer(effect, i, 0);
        } else {
            int side = p->player;
            int pos = p->slot;
            Ov002Slot *obj = &SLOT(side, pos);
            if (p->packed == COPY(obj->card)) {
                Ov002_RemoveSlotFromPlay(effect, side, pos, 0);
            }
        }
    }
    return 0;
}
