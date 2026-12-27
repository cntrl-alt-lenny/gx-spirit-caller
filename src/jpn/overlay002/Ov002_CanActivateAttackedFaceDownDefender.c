#include "game/ov002_areas.h"

/* Ov002_CanActivateAttackedFaceDownDefender: helper(bit0, 11, 0x1846) != 0.
 */

struct F02204c88_F2 {
    unsigned short bit0 : 1;
    unsigned short rest : 15;
};
struct F02204c88_Self {
    unsigned short pad0;
    struct F02204c88_F2 f2;
};

extern int Ov002_SlotHasEffect(unsigned int player, unsigned int slot, unsigned int effectId);

int Ov002_CanActivateAttackedFaceDownDefender(struct F02204c88_Self *self) {
    return Ov002_SlotHasEffect(self->f2.bit0, PLAYER_EFFECTS, 0x1846) != 0;
}
