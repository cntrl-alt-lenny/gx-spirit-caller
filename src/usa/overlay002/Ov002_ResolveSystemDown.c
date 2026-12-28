#include "../game/ov002_effect_steps.h"

enum { TYPE_MACHINE = 7 };

extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern int Ov002_GetFittingSlots(void *effect);
extern int Ov002_RemoveSlotsFromPlay(Ov002Effect *effect, int mask, int flags);
extern int Ov002_CanRemoveFromGrave(int player, int gravePlayer);
extern int Card_IsMonster(int id);
extern unsigned int Card_GetType(int id);
extern void Ov002_QueueRemoveFromPlayByGraveCopy(int player, void *card, int opposing);

/* Removes the fitting cards on the field from play, then the Machines in the other player's grave,
 * one per step. */
int Ov002_ResolveSystemDown(Ov002Effect *effect) {
    int i, id;
    int step = EFFECTS.resolveResult;

    switch (step) {
    case RESOLVE_BEGIN:
        Ov002_BeginEventGroup();
        Ov002_RemoveSlotsFromPlay(effect, Ov002_GetFittingSlots(effect), 0);
        return 0x7f;
    case 0x7f:
        if (Ov002_CanRemoveFromGrave(effect->player, 1 - effect->player)) {
            for (i = DUEL.players[(1 - effect->player) & 1].graveCount - 1; i >= 0; i--) {
                id = DUEL.players[(1 - effect->player) & 1].grave[i].id;
                if (Card_IsMonster(id) && Card_GetType(id) == TYPE_MACHINE) {
                    Ov002_QueueRemoveFromPlayByGraveCopy(1 - effect->player,
                            &DUEL.players[(1 - effect->player) & 1].grave[i], 1);
                    return 0x7f;
                }
            }
        }
        return 0x7e;
    case 0x7e:
        Ov002_EndEventGroup();
        break;
    }
    return 0;
}
