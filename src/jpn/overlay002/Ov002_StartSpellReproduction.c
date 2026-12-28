#include "../game/ov002_effect_steps.h"

extern int Ov002_GetHandSendCostCount(unsigned short *p);
extern void Ov002_RequestSendHandAsCost(int player, int count, int monstersOnly, int spellsOnly);

/* Has the player send Spell Cards from the hand as the cost, except on event 35. */
int Ov002_StartSpellReproduction(Ov002Effect *effect) {
    int count;

    if (effect->event != EVENT_USE_SPELL_TRAP_TABLE) {
        count = Ov002_GetHandSendCostCount((u16 *)effect);
        if (count > 0) {
            Ov002_RequestSendHandAsCost(effect->player, count, 0, 1);
        }
    }
    return 1;
}
