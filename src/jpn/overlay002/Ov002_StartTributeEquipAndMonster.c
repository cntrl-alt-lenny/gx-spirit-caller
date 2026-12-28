#include "../game/ov002_effect_steps.h"

extern int Ov002_GetEquippedSlot(int player, int slot);
extern int Ov002_TributeOwnSlots(int player, int mask);

int Ov002_StartTributeEquipAndMonster(Ov002Effect *effect) {
    int packed = Ov002_GetEquippedSlot(effect->player, effect->slot);
    int sourcePlayer = effect->player;
    unsigned int mask = 0;
    int targetSlot, targetPlayer;

    mask |= 1 << (sourcePlayer * 16 + effect->slot);
    targetPlayer = packed & 0xff;
    targetSlot = ((unsigned short)packed >> 8) & 0xff;
    mask |= 1 << (targetSlot + targetPlayer * 16);
    Ov002_TributeOwnSlots(sourcePlayer ^ effect->swapPlayer, mask);
    effect->targets[0] = Ov002_GetSlotCardId(targetPlayer, targetSlot);
    return 1;
}
