#include "../game/ov002_effects.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_slot_effects.h"

int Ov002_CountFaceUpMonstersLinkedToId(int player, int sourceId) {
    int slot;
    int count;
    char *entry;
    char *row;

    row = (char *)&DUEL.players[player & 1];
    entry = row + 0x30;
    count = 0;
    for (slot = 0; slot < MONSTER_SLOTS; slot++) {
        if (((Ov002Slot *)entry)->card.id != 0) {
            if (CURSOR_SLOT(row).faceUp != 0) {
                if (Ov002_CountEnabledSlotLinksById(player, slot, sourceId) != 0) {
                    count++;
                }
            }
        }
        entry += sizeof(Ov002Slot);
        row += sizeof(Ov002Slot);
    }
    return count;
}
