#include "../game/ov002_effect_steps.h"

extern int Ov002_CanTribute(unsigned int self, int player, int slot);

int Ov002_FitsSlotTributeMonster(Ov002Effect *effect, int player, int slot) {
    return Ov002_CanTribute(effect->player, player, slot) != 0;
}
