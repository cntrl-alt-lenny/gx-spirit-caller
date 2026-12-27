#include "../game/ov002_turn.h"
#include "../game/ov002_effects.h"

extern int Ov002_GetSlotCardId(int player, int slot);
extern void Ov002_QueueSetSlotFlag(int player, int slot, int bit, int enabled);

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
