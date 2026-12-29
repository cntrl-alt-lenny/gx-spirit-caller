#include "../game/ov002_chain.h"
#include "../game/card_text.h"
#include "../game/ov002_activation_summon.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_slot_stats.h"
#include "../game/ov002_summon.h"
#include "../game/ov002_summon_rules.h"

extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effectKey,
        int kindAndParameter,
        unsigned short value);

int Ov002_ResolveReviveRecordedMonsterWithEffect(Ov002Effect *self, Ov002Effect *previous) {
    int packed, sourcePlayer, graveIndex;
    if (self->copy != COPY(SLOT(self->player, self->slot).card)) {
        return 0;
    }
    if (gOv002_Duel.players[self->player & 1].slots[self->slot].faceUp == 0) {
        return 0;
    }
    switch (EFFECTS.resolveResult) {
    case 0x80:
        if (Ov002_CanActivateSpecialSummonWithFreeZone(self, previous) == 0) {
            return 0;
        }
        packed = Ov002_FindCard(self->value);
        sourcePlayer = packed & 0xff;
        graveIndex = (u16)((u32)packed >> 16);
        if (((int)(u16)packed >> 8 & 0xff) == GRAVE &&
                Card_IsMonster(gOv002_Duel.records[self->value].id) != 0 &&
                Ov002_CanSpecialSummonFromGrave(self->player, sourcePlayer, graveIndex) != 0) {
            EFFECTS.targetIndex = Ov002_FindFreeMonsterZone(self->player);
            Ov002_StartSpecialSummonAskPosition(self->player, &gOv002_Duel.players[sourcePlayer &
                    1].grave[graveIndex], 1, (u32)self->id << 16);
            return 0x7f;
        }
        return 0;
    case 0x7f:
        Ov002_QueueAddSlotEffect(self->player, EFFECTS.targetIndex, (u16)((u8)self->player |
                ((u8)self->slot << 8)), 7, 0);
    }
    return 0;
}
