#include "../game/ov002_effect.h"
#include "../game/ov002_costs.h"
#include "../game/ov002_list_actions.h"

int Ov002_CanActivateSpellReproduction(Ov002Effect *p)
{
    if (p->event != EVENT_USE_SPELL_TRAP_TABLE) {
        if (!Ov002_HasSendableHandCost(p->player, Ov002_GetHandSendCostCount(p), p->copy, 0, 1)) {
            return 0;
        }
    }
    return Ov002_CountListableCards(p->player, p->id, 0) > 0;
}
