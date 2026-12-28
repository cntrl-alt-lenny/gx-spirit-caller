#include "../game/ov002_effect_steps.h"

extern int Ov002_FitsSlotDestroyOpposingMonsterTarget(Ov002Effect *effect, int player, int slot);
extern int Ov002_FitsSlotDestroyFaceUpTargetByRule(Ov002Effect *effect, int player, int targetSlot);
extern int Ov002_FitsSlotTributeByStats(Ov002Effect *effect, int player, int slot);
extern int Ov002_FitsSlotDestroyOtherSpellTrap(Ov002Effect *effect, int player, int slot);
extern int Ov002_FitsSlotOwnFaceUpTargetByCardRule(Ov002Effect *effect, int player, int slot);
extern int Ov002_FitsSlotDestroyOtherCardTarget(Ov002Effect *effect, int player, int slot);

int Ov002_FitsSlotTributeOrFollowUpTarget(Ov002Effect *effect, int player, int slot) {
    if (effect->startOK) {
        switch (effect->id) {
        case 0x14c5:
            return Ov002_FitsSlotDestroyFaceUpTargetByRule(effect, player, slot);
        case 0x169b:
            return Ov002_FitsSlotOwnFaceUpTargetByCardRule(effect, player, slot);
        case 0x1753:
            return Ov002_FitsSlotDestroyOtherSpellTrap(effect, player, slot);
        case ICARUS_ATTACK:
            return Ov002_FitsSlotDestroyOtherCardTarget(effect, player, slot);
        case EDGE_HAMMER:
            return Ov002_FitsSlotDestroyOpposingMonsterTarget(effect, player, slot);
        }
    }
    return Ov002_FitsSlotTributeByStats(effect, player, slot);
}
