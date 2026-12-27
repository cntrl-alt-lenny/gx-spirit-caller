#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

struct Arg { unsigned short value; unsigned short side:1; unsigned short pad:13; unsigned short flip:1; unsigned short last:1; };

extern unsigned int Ov002_FilterMovableSlots(int a, unsigned int mask, int b, int c);
extern int Ov002_CountEnabledSlotLinksById(int player, int slot, int sourceId);
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern void Ov002_MarkLeavingSlots(int a, int b, int mode, int source, int e);
extern int Ov002_QueueSlotDeparture(int side, int slot, int kind, int flags, int cause);
extern int Card_IsFusion(int id);
extern int Ov002_UpdateDisabledSlotEffects(void);
extern int Ov002_GetRemoveInsteadMask();
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
u32 Ov002_MoveSlotsByEffect(struct Arg *arg, u32 mask, int kind, int flags)
{
    int i, side, j;
    u32 selected, excluded;
    int bit;
    u32 saved;
    int base;
    int position;
    Ov002Slot *slot;
    int player, index;
    saved = data_ov002_022cf08c.leavingSlots;
    selected = Ov002_FilterMovableSlots((int)arg, mask, kind, (flags & 2) != 0);
    excluded = 0;

    if (flags & 2) {
        for (i = 0; i < 2; i++) {
            side = data_ov002_022cf08c.turnPlayer ^ i;
            base = side << 4;
            for (j = 0, bit = base; j <= 4; bit++, j++) {
                if (selected & (1 << bit)) {
                    if (Ov002_CountEnabledSlotLinksById(side, j, 0x1825) != 0)
                        excluded |= 1 << bit;
                }
            }
            if (arg->value != 0) {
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
        j = data_ov002_022cf08c.turnPlayer ^ i;
        for (bit = 0, side = j << 4; bit <= FIELD_SLOT; side++, bit++) {
            if (selected & (1 << side))
                Ov002_MarkLeavingSlots(j, bit, flags, arg->value, j != arg->side);
        }
    }
    if (data_ov002_022cf08c.leavingSlots != 0) {
        Ov002_UpdateDisabledSlotEffects();
        data_ov002_022cf08c.removeInstead = Ov002_GetRemoveInsteadMask();
        func_ov002_021e2a4c();
        data_ov002_022cf08c.leavingSlots = saved | (selected ^ excluded);
        for (i = 0; i < 2; i++) {
            Ov002Player *row;
            player = data_ov002_022cf08c.turnPlayer ^ i;
            row = &data_ov002_022cf08c.players[player & 1];
            position = player << 4;
            slot = row->slots;
            for (index = 0; index <= FIELD_SLOT; position++, slot++, index++) {
                if (selected & (1 << position)) {
                    int code;
                    if (Card_IsFusion(slot->card.id) != 0 && (kind == HAND || kind == DECK))
                        code = EXTRA_DECK;
                    else
                        code = kind;
                    data_ov002_022cf08c.leavingSlots &= ~(1 << position);
                    Ov002_QueueSlotDeparture(player, index, code, flags + (player != (arg->side ^ arg->flip)) + 0x10000, arg->value);
                }
            }
        }
        func_ov002_021e2b6c();
    }
    return data_ov002_022cf08c.leavingSlots ^ saved;
}
