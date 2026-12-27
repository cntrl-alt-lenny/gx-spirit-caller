#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"

/* Interior label for the request and reply arrays. */
extern struct {
    char pad0[0xa0];
    u16 values[8];
    u16 reply[8];
} data_ov002_022d0d8c;
#define REQUEST data_ov002_022d0d8c

extern int Ov002_CanAttackMonster(int, int, int, int, int mode);

int Ov002_FilterPatricianOfDarknessTarget(int player, int area, int index) {
    int slot;
    if (player == TURN.requestPlayer) {
        slot = area + index;
        if (slot <= LAST_MONSTER_SLOT) {
            if (Ov002_CanAttackMonster(1 - player, REQUEST.values[1], player, slot, 1) != 0) {
                return PICK_TARGET_MASK;
            }
        }
    }
    return 0;
}
