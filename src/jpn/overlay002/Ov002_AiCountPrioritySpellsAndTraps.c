#include "../game/ov002_ai.h"
#include "../game/ov002_effects.h"

extern int Ov002_IsTrapMonster(int player, int slot);
extern int Ov002_AiIsPriorityCard(int id, int excludeConditional);

/* Count the priority cards in the back row and among trap monsters. A face-down card counts
 * only while flag 8 of its slot is set. */
int Ov002_AiCountPrioritySpellsAndTraps(int player) {
    int slot;
    int count = 0;
    Ov002Slot *entry = DUEL.players[player & 1].slots;
    char *cursor = ROW_BYTES(player);

    for (slot = 0; slot <= FIELD_SLOT; slot++, entry++, cursor += sizeof(Ov002Slot)) {
        if (entry->card.id != 0) {
            if (slot < MONSTER_SLOTS) {
                if (Ov002_IsTrapMonster(player, slot) == 0) {
                    continue;
                }
            }
            if (CURSOR_SLOT(cursor).faceUp != 0 || ((CURSOR_SLOT(cursor).flags >> 8) & 1) != 0) {
                if (Ov002_AiIsPriorityCard(entry->card.id, 1) != 0) {
                    count++;
                }
            }
        }
    }
    return count;
}
