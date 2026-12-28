#include "game/ov002_areas.h"
#include "../game/ov002_chain.h"

extern unsigned int Ov002_FilterMovableSlots(Ov002Effect *a, unsigned int mask, int b, int c);
extern int Ov002_CountEnabledSlotLinksById(int player, int slot, int sourceId);
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern void Ov002_MarkLeavingSlots(int player, int slot, int flags, int sourceId, int opposing);
extern int Ov002_QueueSlotDeparture(int side, int slot, int kind, int flags, int cause);
extern int Card_IsFusion(int id);
extern int Ov002_UpdateDisabledSlotEffects(void);
extern int Ov002_GetRemoveInsteadMask();
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
u32 Ov002_MoveSlotsByEffect(Ov002Effect *arg, u32 mask, int kind, int flags)
{
    int i, side, j;
    u32 selected, excluded;
    int bit;
    u32 saved;
    int base;
    int position;
    Ov002Slot *slot;
    int player, index;
    saved = gOv002_Duel.leavingSlots;
    selected = Ov002_FilterMovableSlots(arg, mask, kind, (flags & 2) != 0);
    excluded = 0;

    if (flags & 2) {
        for (i = 0; i < 2; i++) {
            side = gOv002_Duel.turnPlayer ^ i;
            base = side << 4;
            for (j = 0, bit = base; j <= 4; bit++, j++) {
                if (selected & (1 << bit)) {
                    if (Ov002_CountEnabledSlotLinksById(side, j, 0x1825) != 0)
                        excluded |= 1 << bit;
                }
            }
            if (arg->id != 0) {
                for (bit = 5, j = base + 5; bit <= FIELD_SLOT; j++, bit++) {
                    if (selected & (1 << j)) {
                        if (Ov002_SlotHasEffect(side, bit, 0x1513) != 0)
                            excluded |= 1 << j;
                    }
                }
            }
        }
    }
    for (i = 0; i < 2; i++) {
        j = gOv002_Duel.turnPlayer ^ i;
        for (bit = 0, side = j << 4; bit <= FIELD_SLOT; side++, bit++) {
            if (selected & (1 << side))
                Ov002_MarkLeavingSlots(j, bit, flags, arg->id, j != arg->player);
        }
    }
    if (gOv002_Duel.leavingSlots != 0) {
        Ov002_UpdateDisabledSlotEffects();
        gOv002_Duel.removeInstead = Ov002_GetRemoveInsteadMask();
        Ov002_BeginEventGroup();
        gOv002_Duel.leavingSlots = saved | (selected ^ excluded);
        for (i = 0; i < 2; i++) {
            Ov002Player *row;
            player = gOv002_Duel.turnPlayer ^ i;
            row = &gOv002_Duel.players[player & 1];
            position = player << 4;
            slot = row->slots;
            for (index = 0; index <= FIELD_SLOT; position++, slot++, index++) {
                if (selected & (1 << position)) {
                    int code;
                    if (Card_IsFusion(slot->card.id) != 0 && (kind == HAND || kind == DECK))
                        code = EXTRA_DECK;
                    else
                        code = kind;
                    gOv002_Duel.leavingSlots &= ~(1 << position);
                    Ov002_QueueSlotDeparture(player, index, code, flags + (player != (arg->player ^ arg->swapPlayer)) + 0x10000, arg->id);
                }
            }
        }
        Ov002_EndEventGroup();
    }
    return gOv002_Duel.leavingSlots ^ saved;
}
