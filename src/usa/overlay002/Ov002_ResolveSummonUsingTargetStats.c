#include "../game/ov002_chain.h"
#include "game/ov002_core.h"

extern int Ov002_CountFreeMonsterZones(int player);
extern int Ov002_FindFreeMonsterZone(int player);
extern void Ov002_ComputeCardStats(int player, int slot, Ov002CardStats *stats);
extern int Ov002_CanSpecialSummon(int player);
extern int Ov002_IsSummonTypeAllowed(int unused0, int unused1);
extern int Ov002_IsSummonAttributeValueAllowed(int player, int attribute);
extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effectKey,
        int kindAndParameter,
        unsigned short value);
extern u16 Ov002_GetTargetSlot(Ov002Effect *effect, int index);
extern int Ov002_IsTargetStillThere(Ov002Effect *effect, int index, int *location);
extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern void Ov002_StartSpecialSummonAskPosition(int player, Ov002CardWord *card,
        int faceUp, int sourceAndFlags);

int Ov002_ResolveSummonUsingTargetStats(Ov002Effect *self) {
    switch (EFFECTS.resolveResult) {
    case 0x80: {
        int pair, side, index;
        Ov002CardStats card;

        if (Ov002_CountFreeMonsterZones(self->player) == 0) {
            return 0;
        }
        if (Ov002_CanSpecialSummon(self->player) == 0) {
            return 0;
        }
        if (Ov002_IsTargetStillThere(self, 0, 0) != 0) {
            pair = Ov002_GetTargetSlot(self, 0);
            side = (u8)pair;
            index = ((int)(u16)pair >> 8) & 0xff;
            if (Ov002_EffectStillFitsSlot(self, side, index) != 0) {
                Ov002_ComputeCardStats(side, index, &card);
                if (Ov002_IsSummonAttributeValueAllowed(self->player, card.attribute) != 0 &&
                    Ov002_IsSummonTypeAllowed(self->player, card.kind) != 0) {
                    Ov002CardWord cmd = {0};
                    cmd.id = 0x1608;
                    cmd.player = self->player;
                    EFFECTS.targetIndex = Ov002_FindFreeMonsterZone(self->player);
                    Ov002_StartSpecialSummonAskPosition(self->player, &cmd, 1, (self->id << 16) |
                            1);
                    return 0x7f;
                }
            }
        }
        break;
    }
    case 0x7f: {
        Ov002CardStats card;
        int pair, stat;
        pair = Ov002_GetTargetSlot(self, 0);
        Ov002_ComputeCardStats((u8)pair, ((int)(u16)pair >> 8) & 0xff, &card);
        Ov002_QueueAddSlotEffect(self->player, EFFECTS.targetIndex, 0x1608, 5,
                (u16)((u8)((u8)(card.attribute & 15) | ((u8)(card.level & 15) << 4)) |
                ((u8)card.kind << 8)));
        stat = card.attack;
        if (stat > 0xffff) {
            stat = 0xffff;
        }
        Ov002_QueueAddSlotEffect(self->player, EFFECTS.targetIndex, 0x1608, 5, (u16)stat);
        stat = card.defense;
        if (stat > 0xffff) {
            stat = 0xffff;
        }
        Ov002_QueueAddSlotEffect(self->player, EFFECTS.targetIndex, 0x1608, 5, (u16)stat);
        break;
    }
    }
    return 0;
}
