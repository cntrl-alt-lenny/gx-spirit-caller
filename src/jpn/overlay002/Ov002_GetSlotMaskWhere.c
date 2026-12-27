#include "../game/ov002_effects.h"
#include "../game/ov002_chain.h"

u32 Ov002_GetSlotMaskWhere(void *effect, Ov002SlotTest test) {
    u32 result = 0;
    int player = 0;
    int slot;
    int shift = 0;
    char *row;

    for (; player < 2; player++) {
        row = (char *)&DUEL.players[player & 1];
        slot = 0;
        for (; slot <= FIELD_SLOT; slot++) {
            if (((CURSOR_SLOT(row).flags >> 2) & 1) == 0) {
                if (test(effect, player, slot) != 0) {
                    result |= 1 << (slot + shift);
                }
            }
            row += sizeof(Ov002Slot);
        }
        shift += 16;
    }
    return result;
}
