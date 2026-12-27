#include "../game/ov002_effects.h"
#include "../game/ov002_chain.h"

int Ov002_CountPlayerSlotsWhere(void *effect, int player, Ov002SlotTest test) {
    int count = 0;
    int slot;
    char *row = (char *)&DUEL.players[player & 1];

    EFFECTS.recheckingSlot = 0;
    for (slot = 0; slot <= FIELD_SLOT; slot++, row += sizeof(Ov002Slot)) {
        if ((CURSOR_SLOT(row).flags >> 2) & 1) {
            continue;
        }
        if (test(effect, player, slot) != 0) {
            count++;
        }
    }
    return count;
}
