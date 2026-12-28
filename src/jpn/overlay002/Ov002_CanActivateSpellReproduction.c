#include "../game/ov002_effect.h"

extern int Ov002_GetHandSendCostCount(Ov002Effect *p);
extern int Ov002_HasSendableHandCost(int player, int remaining, int excluded, int check, int kind);
extern int Ov002_CountListableCards(int player, int card, int filter);

int Ov002_CanActivateSpellReproduction(Ov002Effect *p)
{
    if (p->event != 0x23) {
        if (!Ov002_HasSendableHandCost(p->player, Ov002_GetHandSendCostCount(p), p->copy, 0, 1)) {
            return 0;
        }
    }
    return Ov002_CountListableCards(p->player, p->id, 0) > 0;
}
