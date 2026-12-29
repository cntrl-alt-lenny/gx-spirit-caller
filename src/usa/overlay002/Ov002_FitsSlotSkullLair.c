#include "../game/ov002_effect.h"
#include "../game/ov002_player.h"
#include "../game/ov002_effect_rows.h"
#include "../game/ov002_slot_stats.h"

typedef unsigned short u16;

int Ov002_FitsSlotSkullLair(Ov002Effect *self, int player, int idx) {
    int off, slot;
    if (idx >= 5) return 0;
    off = (player & 1) * 0x868;
    slot = idx * 20;
    if (((Ov002Player *)((int)(gOv002_Duel + off) + slot))->slots[0].card.id == 0) return 0;
    /* Keep the byte offset for faceUp to match the indexed load. */
    if (*(u16 *)(gOv002_Duel_SlotActive + off + slot) != 0) {
        if (self->targets[1] != 0) {
            if (self->targets[1] == Ov002_GetSlotLevel(player, idx)) return 1;
        }
        return 0;
    }
    return 0;
}

