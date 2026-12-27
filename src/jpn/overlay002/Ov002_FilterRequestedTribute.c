#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"

/* Interior label for the request and reply arrays. */
extern struct {
    char pad0[0xa0];
    u16 values[8];
    u16 reply[8];
} data_ov002_022d0d8c;
#define REQUEST data_ov002_022d0d8c
extern u16 data_ov002_022d0e3c[];

extern int Ov002_CanTribute(int self, int player, int slot);
extern int Ov002_GetSlotType(int player, int slot);

int Ov002_FilterRequestedTribute(int player, int area, int index) {
    int slot = area + index;
    int requiredType;
    if (slot <= LAST_MONSTER_SLOT && Ov002_CanTribute(TURN.requestPlayer, player, slot) != 0) {
        if (REQUEST.values[0] != (u16)((u8)player | ((u8)slot << 8))) {
            requiredType = ((int)REQUEST.values[1] >> 8) & 0xff;
            if (requiredType != 0 && requiredType != Ov002_GetSlotType(player, slot)) {
                return 0;
            }
            return (data_ov002_022d0e3c[player + 1] & (1 << slot)) ? 0 : PICK_TARGET_MASK;
        }
    }
    return 0;
}
