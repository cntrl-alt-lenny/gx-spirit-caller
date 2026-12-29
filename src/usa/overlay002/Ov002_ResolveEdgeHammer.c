#include "../game/ov002_effect_steps.h"
#include "../game/ov002_costs.h"
#include "../game/ov002_events.h"
#include "../game/ov002_leave_field.h"

extern int Card_GetAttack(int id);

/* Destroys the target, then deals its printed attack as damage to the other player. */
int Ov002_ResolveEdgeHammer(Ov002Effect *effect) {
    if (Ov002_IsTargetStillThere(effect, 0, 0) != 0) {
        u32 target = Ov002_GetTargetSlot(effect, 0);
        int player = target & 0xff;
        int slot = ((u16)target >> 8) & 0xff;
        if (Ov002_EffectStillFitsSlot(effect, player, slot) != 0) {
            Ov002_BeginEventGroup();
            if (Ov002_TryDestroySlot(effect, player, slot) != 0) {
                int attack = Card_GetAttack(DUEL.players[player & 1].slots[slot].card.id);
                Ov002_DealEffectDamage(effect,1 - effect->player, attack);
            }
            Ov002_EndEventGroup();
        }
    }
    return 0;
}
