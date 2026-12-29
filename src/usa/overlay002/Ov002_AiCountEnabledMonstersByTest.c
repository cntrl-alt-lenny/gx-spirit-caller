#include "../game/ov002_ai.h"
#include "../game/ov002_effects.h"
#include "../game/ov002_ai_targets.h"
#include "../game/ov002_slot_stats.h"

/* Count the player's face-up monsters with working effects whose card ID passes the test. */
int Ov002_AiCountEnabledMonstersByTest(int player, int (*test)(int)) {
    int slot;
    int count;
    char *cursor = ROW_BYTES(player);

    for (slot = count = 0; slot < MONSTER_SLOTS; slot++, cursor += sizeof(Ov002Slot)) {
        u32 flags = CURSOR_SLOT(cursor).flags;
        u16 faceUp = CURSOR_SLOT(cursor).faceUp;

        if (EFFECT_ACTIVE(faceUp, flags)) {
            if (test(Ov002_GetSlotCardId(player, slot)) != 0) {
                count++;
            }
        }
    }
    return count;
}
