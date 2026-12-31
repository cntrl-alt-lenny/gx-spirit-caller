#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_slot_stats.h"

extern int Card_IsToken(int id);
extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effectKey,
        int kindAndParameter,
        unsigned short value);
int Ov002_ResolveCopyTargetCardId(Ov002Effect *self) {
    int player = self->player;
    int row = self->slot;
    int value;
    int side;
    int slot;
    if (self->copy != gOv002_Duel.players[player & 1].slots[row].card.index * 2 + gOv002_Duel.players[player & 1].slots[row].card.player) {
        return 0;
    }
    if (gOv002_Duel.players[player & 1].slots[row].active == 0) {
        return 0;
    }
    if (Ov002_IsTargetStillThere(self, 0, 0) != 0) {
        value = Ov002_GetTargetSlot(self, 0);
        side = (unsigned char)value;
        slot = (unsigned char)((u16)value >> 8);
        if (Ov002_EffectStillFitsSlot(self, side, slot) != 0) {
            if (Card_IsToken(gOv002_Duel.players[side & 1].slots[slot].card.id) == 0 && self->id != Ov002_GetSlotCardId(side, slot)) {
                Ov002_QueueRemoveSlotEffect(self->player, self->slot, 0xfb6, 1);
                Ov002_QueueSetSlotCounter(self->player, self->slot, 0);
                value = gOv002_Duel.players[side & 1].slots[slot].card.id;
                if (self->id == value) {
                    value = Ov002_GetSlotCardId(side, slot);
                }
                Ov002_QueueAddSlotEffect(self->player, self->slot, self->id, 2, (u16)value);
            }
        }
    }
    return 0;
}
