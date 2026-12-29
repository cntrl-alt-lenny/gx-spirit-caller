#include "../game/ov002_effect_steps.h"
#include "../game/ov002_summon.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_effects.h"
#include "../game/ov002_request.h"

/* Take control of the monster whose summon started this effect, if the opponent still has it. */
int Ov002_ResolveChthonianPolymer(Ov002Effect *effect) {
    Ov002SummonEvent *summon = &effect->detail.summon;
    int location = Ov002_FindCard(summon->copy);
    int player = location & 0xff;
    int slot = ((u16)location >> 8) & 0xff;

    if (player != effect->player) {
        Ov002Slot *slots = DUEL.players[player & 1].slots;

        if (COPY(slots[slot].card) == summon->copy) {
            Ov002_TryAddSlotEffect(effect, player, slot, effect->id, 5, effect->player);
            if (player != effect->player && Ov002_IsSlotUnaffectedByEffect(effect, player, slot) == 0 &&
                    Ov002_CanChangeControl(player, slot, effect->id) != 0) {
                Ov002_RequestChangeControl(player, slot);
            }
        }
    }
    return 0;
}
