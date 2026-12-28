#include "../game/ov002_chain.h"

extern int Ov002_RemoveSlotAndKeepEffects(Ov002Effect *effect, int player, int slot, int flags);
extern int Ov002_GetSlotController(int player, int slot, int keptOnly);
extern void Ov002_AddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);

int Ov002_ResolveRemoveSelfKeepingEffects(Ov002Effect *effect) {
    if (effect->category == 1) {
        int player = effect->player;
        int slot = effect->slot;

        if (effect->copy != DUEL.players[player & 1].slots[slot].card.index * 2 +
                                DUEL.players[player & 1].slots[slot].card.player) {
            return 0;
        }
        if (DUEL.players[player & 1].slots[slot].active == 0) {
            return 0;
        }
        if (Ov002_RemoveSlotAndKeepEffects(effect, player, slot, 0x2000) != 0) {
            int controller = Ov002_GetSlotController(effect->player, effect->slot, 1);
            u16 value = (effect->copy << 3) + (controller << 2) + 1;

            Ov002_AddPlayerEffect(effect->player, effect->id, 0x21, value);
        }
    }
    return 0;
}
