#include "../game/ov002_ai.h"

extern unsigned short Ov002_GetTargetSlot(Ov002Effect *, int);
extern unsigned short Ov002_FindAttachedUnion(int player, int slot, int requireActive);
extern int Card_IsUnion(int id);
extern int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect, Ov002Effect *unusedContext);
extern int Ov002_EffectFitsSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_FindFreeSpellZone(int self);

int Ov002_AiRepliesWithFormationUnion(Ov002Effect *effect, Ov002Effect *previous) {
    int slot;
    int id;

    if (!previous) {
        return 0;
    }
    if (previous->player == effect->player) {
        return 0;
    }
    if (previous->targetCount != 1) {
        goto reject;
    }
    {
        int packed;
        unsigned char targetSlot;
        packed = Ov002_GetTargetSlot(previous, 0);
        targetSlot = (unsigned char)(((unsigned short)packed) >> 8);
        if (targetSlot > 10) {
            goto reject;
        }
        packed = Ov002_GetTargetSlot(previous, 0);
        slot = (unsigned char)(((unsigned short)packed) >> 8);
        if ((packed & 0xff) != effect->player) {
            return 0;
        }
        packed = Ov002_FindAttachedUnion(effect->player, slot, 0);
        if (packed != 0xffff) {
            if ((packed & 0xff) == effect->player) {
                slot = (unsigned char)(((unsigned short)packed) >> 8);
            }
        }
    }
    id = DUEL.players[effect->player & 1].slots[slot].card.id;
    if (!Card_IsUnion(id)) {
        goto reject;
    }
    if (slot >= 5) {
        effect->targets[2] = 2;
        if (!Ov002_CanActivateSpecialSummonWithFreeZone(effect, previous)) {
            goto reject;
        }
        if (!Ov002_EffectFitsSlot(effect, effect->player, slot)) {
            goto reject;
        }
        return 1;
    } else {
        effect->targets[2] = 1;
        if (Ov002_FindFreeSpellZone(effect->player) < 0) {
            goto reject;
        }
        if (Ov002_EffectFitsSlot(effect, effect->player, slot) != 0) {
            return 1;
        }
    }
reject:
    return 0;
}
