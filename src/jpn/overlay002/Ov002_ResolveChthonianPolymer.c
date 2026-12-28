#include "../game/ov002_effect_steps.h"
#include "../game/ov002_summon.h"

extern u32 Ov002_FindCard(u32 copy);
extern int Ov002_CanChangeControl(int player, int slot, int cardId);
/* Queue an effect for the slot, unless its card is unaffected. */
extern int Ov002_TryAddSlotEffect(Ov002Effect *effect, int player, int slot, u16 keyOrSource,
        u16 kindAndParameter,
        u16 value);
extern void Ov002_RequestChangeControl(int player, int slot);

/* Take control of the monster whose summon started this effect, if the opponent still has it. */
int Ov002_ResolveChthonianPolymer(Ov002Effect *effect) {
    Ov002SummonEvent *summon = (Ov002SummonEvent *)&effect->value;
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
