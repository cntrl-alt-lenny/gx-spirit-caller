#include "../game/ov002_effect_steps.h"
#include "../game/ov002_costs.h"
#include "../game/ov002_events.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_resolve_summon.h"

int Ov002_ResolveAttachOrDestroyEquippedMonster(Ov002Effect *effect, Ov002Effect *previous) {
    int player, idx;
    int pair;
    Ov002Slot *slot;

    if (effect->event == 2) {
        slot = DUEL.players[effect->player & 1].slots;
        if (effect->copy != COPY(slot[effect->slot].card)) {
            return 0;
        }
        Ov002_BeginEventGroup();
        pair = Ov002_GetEquippedSlot(effect->player, effect->slot);
        player = (u8)pair;
        idx = (u8)((u16)pair >> 8);
        if (effect->id == BLAST_SPHERE) {
            Ov002_DestroySlotBySourceId(effect->player, effect->slot, 0, 0);
        }
        if (Ov002_CanOpposingCardDestroySlot(player, idx, effect->id, effect->slot, 1)) {
            if (!Ov002_IsUnaffectedBySpell(player, idx, player != effect->player)) {
                Ov002_DestroySlotBySourceId(player, idx, player != effect->player, effect->id);
            }
        }
        if (effect->id == BLAST_SPHERE) {
            Ov002_DealEffectDamage(effect, 1 - effect->player, Ov002_GetSlotAttack(player, idx));
        }
        Ov002_EndEventGroup();
        return 0;
    }
    return Ov002_ResolveEquipSelfOrChangeLifePoints(effect, previous);
}
