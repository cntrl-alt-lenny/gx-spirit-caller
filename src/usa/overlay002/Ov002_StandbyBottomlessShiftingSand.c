#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"

extern char gOv002_HandCounts[]; /* First player's hand count. */
enum { BOTTOMLESS_SHIFTING_SAND = 0x1540 };

extern int Ov002_IsCardActiveAt(int player, int slot, int cardId);
extern int Ov002_DestroySlotByCardId(int player, int slot, int opposing, int cardId);

int Ov002_StandbyBottomlessShiftingSand(int player) {
    int slot;
    if (*(u32 *)(gOv002_HandCounts + (player & 1) * sizeof(Ov002Player)) <= 4) {
        for (slot = FIRST_BACK_ROW; slot < FIELD_SLOT; slot++) {
            if (Ov002_IsCardActiveAt(player, slot, BOTTOMLESS_SHIFTING_SAND) != 0) {
                Ov002_DestroySlotByCardId(player, slot, 0, 0);
                return 0;
            }
        }
    }
    return 1;
}
