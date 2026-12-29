#include "../game/ov002_duel.h"
#include "game/ov002_areas.h"
#include "game/ov002_command_ids.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_slot_effects.h"

#include "ov002_core.h"

struct CardWord {
    unsigned int id : 13;
    unsigned int player : 1;
    unsigned int : 8;
    unsigned int index : 8;
    unsigned int : 2;
};

void Ov002_DisableSlotCopyAndShowNegation(int player, int area, int copy) {
    if (area <= FIELD_SLOT) {
        char *rowptr = (char *)&gOv002_Duel + (player & 1) * 0x868;
        struct CardWord *w = (struct CardWord *)((rowptr + 0x30) + area * 0x14);
        int slotCopy = w->player + (w->index << 1);
        if (copy == slotCopy) {
            Ov002_SetSlotEffectsDisabled(player, area, 1);
        }
    }
    int packed = (player != 0) ? DUEL_CMD_PLAYER_BIT : 0;
    packed |= DUEL_CMD_SCREEN_21;
    Ov002_QueueCommand((u16)packed, (u16)area, (u16)copy, 0);
}
