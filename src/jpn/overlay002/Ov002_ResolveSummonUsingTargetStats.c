#include "../game/ov002_duel.h"
#include "game/ov002_core.h"
#include "../game/ov002_effect.h"

struct State { char pad[0x5a8]; int state, slot; };
struct Card { int v[11]; };
extern struct State gOv002_Chain;
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_FindFreeMonsterZone(int arg0);
extern void Ov002_ComputeCardStats(int player, int slot, Ov002CardStats *ctx);
extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_IsSummonTypeAllowed(int unused0, int unused1);
extern int Ov002_IsSummonAttributeValueAllowed(int player, int attribute);
extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effect, int kind,
        unsigned short value);
extern u16 Ov002_GetTargetSlot(Ov002Effect *, int);
extern int Ov002_IsTargetStillThere(Ov002Effect *effect, int idx, int *out);
extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern void Ov002_StartSpecialSummonAskPosition(int player, struct Ov002CardWord *card, int faceUp, int sourceAndFlags);
int Ov002_ResolveSummonUsingTargetStats(Ov002Effect *self) {
    switch (gOv002_Chain.state) {
    case 0x80: {
        int pair, side, index;
        struct Card card;

        if (Ov002_CountFreeMonsterZones(self->player) == 0) return 0;
        if (Ov002_CanSpecialSummon(self->player) == 0) return 0;
        if (Ov002_IsTargetStillThere(self, 0, 0) != 0) {
            pair = Ov002_GetTargetSlot(self, 0);
            side = (u8)pair;
            index = ((int)(u16)pair >> 8) & 0xff;
            if (Ov002_EffectStillFitsSlot(self, side, index) != 0) {
                Ov002_ComputeCardStats(side, index, (Ov002CardStats *)&card);
                if (Ov002_IsSummonAttributeValueAllowed(self->player, card.v[2]) != 0 &&
                    Ov002_IsSummonTypeAllowed(self->player, card.v[1]) != 0) {
                    Ov002CardWord cmd = {0};
                    cmd.id = 0x1608;
                    cmd.player = self->player;
                    gOv002_Chain.slot = Ov002_FindFreeMonsterZone(self->player);
                    Ov002_StartSpecialSummonAskPosition(self->player, &cmd, 1, (self->id << 16) | 1);
                    return 0x7f;
                }
            }
        }
        break;
    }
    case 0x7f: {
        struct Card card;
        int pair, val;
        pair = Ov002_GetTargetSlot(self, 0);
        Ov002_ComputeCardStats((u8)pair, ((int)(u16)pair >> 8) & 0xff, (Ov002CardStats *)&card);
        Ov002_QueueAddSlotEffect(self->player, gOv002_Chain.slot, 0x1608, 5, (u16)((u8)((u8)(card.v[2] & 15) | ((u8)(card.v[4] & 15) << 4)) | ((u8)card.v[1] << 8)));
        val = card.v[5];
        if (val > 0xffff) val = 0xffff;
        Ov002_QueueAddSlotEffect(self->player, gOv002_Chain.slot, 0x1608, 5, (u16)val);
        val = card.v[6];
        if (val > 0xffff) val = 0xffff;
        Ov002_QueueAddSlotEffect(self->player, gOv002_Chain.slot, 0x1608, 5, (u16)val);
        break;
    }
    }
    return 0;
}
