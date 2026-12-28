#include "../game/ov002_chain.h"
#include "game/ov002_core.h"

extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetAttribute(int id);
extern unsigned int Card_GetLevel(int id);
extern int Ov002_CountFreeMonsterZones(int player);
extern int Ov002_FindFreeMonsterZone(int player);
extern int Ov002_IsSlotUnaffectedByEffect(Ov002Effect *effect, int player, int slot);
extern int Ov002_CanSpecialSummon(int player);
extern int Ov002_IsSummonTypeAndAttributeAllowed(int player, int cardId);
extern int Ov002_GetSlotCardId(int player, int slot);
extern void Ov002_ComputeCardStats(int player, int slot, Ov002CardStats *stats);
extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effectKey,
        int kindAndParameter,
        unsigned short value);
extern u16 Ov002_GetTargetSlot(Ov002Effect *effect, int index);
extern int Ov002_IsTargetStillThere(Ov002Effect *effect, int index, int *location);
extern void Ov002_StartSpecialSummonAskPosition(int player, Ov002CardWord *card,
        int faceUp, int sourceAndFlags);

int Ov002_ResolveSummonTargetStatCopy(Ov002Effect *self) {
    int pair, side, slot;

    Ov002CardStats info;
    int type, attribute, level;
    int value;
    switch(EFFECTS.resolveResult) {
    case 0x80:
        if (!Ov002_CountFreeMonsterZones(self->player)) {
            return 0;
        }
        if (!Ov002_CanSpecialSummon(self->player)) {
            return 0;
        }
        if (Ov002_IsTargetStillThere(self, 0, 0)) {
            pair = Ov002_GetTargetSlot(self, 0);
            side = (u8)pair;
            slot = (u8)((u16)pair >> 8);
            if (SLOT(side, slot).faceUp != 0) {
                if (!Ov002_IsSlotUnaffectedByEffect(self, side, slot)) {
                    if (Ov002_IsSummonTypeAndAttributeAllowed(self->player,
                            Ov002_GetSlotCardId(side, slot))) {
                        Ov002CardWord cmd = {0};
                        cmd.id = 0x1602;
                        cmd.player = self->player;
                        EFFECTS.targetIndex = Ov002_FindFreeMonsterZone(self->player);
                        Ov002_StartSpecialSummonAskPosition(self->player, &cmd, 1,(self->id << 16) |
                                1);
                        return 0x7f;
                    }
                }
            }
        }
        break;
    case 0x7f:
        pair = Ov002_GetTargetSlot(self, 0);
        side = (u8)pair;
        slot = (u8)((u16)pair >> 8);
        Ov002_ComputeCardStats(side, slot, &info);
        type = Card_GetType(info.id);
        attribute = Card_GetAttribute(info.id);
        level = Card_GetLevel(info.id);
        Ov002_QueueAddSlotEffect(self->player, EFFECTS.targetIndex, 0x1602,
                5,(u16)((u8)((attribute & 15) | ((u8)(level & 15) << 4)) | ((u8)type << 8)));
        value = info.baseAttack;
        if (value > 0xffff) {
            value = 0xffff;
        }
        Ov002_QueueAddSlotEffect(self->player, EFFECTS.targetIndex, 0x1602, 5,(u16)value);
        value = info.baseDefense;
        if (value > 0xffff) {
            value = 0xffff;
        }
        Ov002_QueueAddSlotEffect(self->player, EFFECTS.targetIndex, 0x1602, 5,(u16)value);
        Ov002_QueueAddSlotEffect(side, slot,(u16)((u8)self->player |
                ((u8)EFFECTS.targetIndex << 8)), 7, 0);
        break;
    }
    return 0;
}


