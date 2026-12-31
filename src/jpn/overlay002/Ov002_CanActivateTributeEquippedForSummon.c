#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_list_actions.h"
#include "../game/ov002_slot_effects.h"
#include "../game/ov002_slot_stats.h"
#include "../game/ov002_summon_rules.h"

typedef unsigned short u16;
int Ov002_CanActivateTributeEquippedForSummon(Ov002Effect *self) {
    int slot;
    int side = self->player ^ self->swapPlayer;
    int row;
    slot = Ov002_GetEquippedSlot(self->player, self->slot);
    if (slot == 0xffff) {
        return 0;
    }
    if (!Ov002_SlotHasEffect(self->player, self->slot, self->id)) {
        return 0;
    }
    row = (unsigned char)(slot >> 8);
    slot = (unsigned char)slot;
    if (!Ov002_CanTribute(side, slot, row)) {
        return 0;
    }
    if (!Ov002_CountFreeMonsterZonesUncapped(side)) {
        if (slot != side || !Ov002_IsZoneUsable(slot, row)) {
            return 0;
        }
    }
    if (!Ov002_CanSpecialSummon(side)) {
        return 0;
    }
    if ((int)gOv002_Duel.players[self->player & 1].deckCount == 0) {
        int value = Ov002_GetCardListArgument(self);
        if (!Ov002_CountListableCards(self->player, self->id, value)) {
            return 0;
        }
    }
    return 1;
}
