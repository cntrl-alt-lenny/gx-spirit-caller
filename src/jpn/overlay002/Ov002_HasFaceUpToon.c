#include "../game/ov002_effects.h"
#include "../game/ov002_field_counts.h"

extern int Card_IsToon(int id);

extern int Card_IsToon(int id);

int Ov002_HasFaceUpToon(int player) {
    int slot;
    Ov002Slot *entry;
    char *cursor = ROW_BYTES(player);

    entry = &CURSOR_SLOT(cursor);
    for (slot = 0; slot < MONSTER_SLOTS; slot++, entry++, cursor += sizeof(Ov002Slot)) {
        if (entry->card.id != 0 && CURSOR_SLOT(cursor).faceUp != 0) {
            if (Card_IsToon(entry->card.id) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
