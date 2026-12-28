#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"

extern int Ov002_ResolveSummonDeckChoiceByPosition(Ov002Effect *effect);
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Card_IsElementalHero(int id);
extern int Ov002_IsNormalMonsterInSlot(int player, int slot);
extern int Ov002_TryAddSlotEffect(Ov002Effect *effect, int player, int slot, u16 keyOrSource,
        u16 kindAndParameter, u16 value);

int Ov002_ResolveHEROFlash(Ov002Effect *effect)
{
    int r = Ov002_ResolveSummonDeckChoiceByPosition(effect);
    int i;
    if (r == 0) {
        for (i = 0; i <= 4; i++) {
            int t = Ov002_GetSlotCardId(effect->player, i);
            if (t) {
                if (gOv002_Duel.players[effect->player & 1].slots[i].active) {
                    if (Card_IsElementalHero(t)) {
                        if (Ov002_IsNormalMonsterInSlot(effect->player, i)) {
                            Ov002_TryAddSlotEffect(effect, effect->player, i, effect->id, 2, 0);
                        }
                    }
                }
            }
        }
    }
    return r;
}
