#include "../game/ov002_turn.h"
#include "../game/ov002_effects.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_recheck.h"
#include "../game/ov002_slot_stats.h"

int Ov002_ClearCard1744Flag5(void) {
    int player;
    int slot;
    int pass;

    for (pass = 0; pass < 2; pass++) {
        player = TURN.turnPlayer ^ pass;
        for (slot = 0; slot <= LAST_MONSTER_SLOT; slot++) {
            if (Ov002_GetSlotCardId(player, slot) == 0x1744) {
                Ov002_QueueSetSlotFlag(player, slot, 5, 0);
            }
        }
    }
    return 0;
}
