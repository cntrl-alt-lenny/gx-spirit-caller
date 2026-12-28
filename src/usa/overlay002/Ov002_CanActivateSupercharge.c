#include "../game/ov002_effect.h"
#include "../game/ov002_duel.h"


extern u32 gOv002_Battle;

extern int Ov002_CountMonsters(int player);
extern int Ov002_CountFittingSlots(Ov002Effect *effect);

int Ov002_CanActivateSupercharge(Ov002Effect *p) {
    if (p->event != 0x12)
        return 0;
    if (p->value == 0)
        return 0;
    if (gOv002_Battle != 1 - p->player)
        return 0;
    if (gOv002_Duel.players[p->player & 1].deckCount < 2)
        return 0;
    if (Ov002_CountMonsters(p->player) != 0) {
        int a = Ov002_CountMonsters(p->player);
        if (a == Ov002_CountFittingSlots(p))
            return 2;
    }
    return 0;
}
