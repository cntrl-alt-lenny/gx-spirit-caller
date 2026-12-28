#include "../game/ov002_turn.h"
#include "game/ov002_core.h"

extern int Ov002_IsSlotProhibited(int a, int b);
extern int Ov002_CheckSlotActivationProhibition(int player, int slot, int index);
extern void Ov002_ComputeCardStats(int player, int slot, Ov002CardStats *stats);
extern int Ov002_GetSlotRelationKind(Ov002CardStats *ctx, int side, int slot, int other, int index);
extern int Ov002_IsSlotTargetedBySlot(int a, int b, unsigned int c, unsigned int d);

/* The low byte selects the relation marker. Bit 8 also marks a targeting link. */
void Ov002_BuildSlotRelations(int player, int slot, u16 out[2][FIELD_SLOT + 1]) {
    Ov002CardStats selected;
    Ov002CardStats other;
    int side, index;
    Ov002Slot *row;

    for (side = 0; side < 2; side++) {
        for (index = 0; index <= FIELD_SLOT; index++) {
            out[side][index] = 0;
        }
    }
    if (slot > FIELD_SLOT) {
        return;
    }
    if (SLOT(player, slot).card.id == 0) {
        return;
    }
    if (slot < FIRST_BACK_ROW && Ov002_IsSlotProhibited(player, slot) != 0) {
        out[player][slot] = 7;
    } else if (SLOT(player, slot).active != 0) {
        if ((SLOT(player, slot).flags >> 6) & 1) {
            out[player][slot] = 7;
        }
    } else if (player == DUEL_INFO.localPlayer && slot >= FIRST_BACK_ROW &&
            Ov002_CheckSlotActivationProhibition(player, slot, 0) != 0) {
        out[player][slot] = 7;
    }
    Ov002_ComputeCardStats(player, slot, &selected);
    for (side = 0; side < 2; side++, out++) {
        row = DUEL.players[side & 1].slots;
        for (index = 0; index <= FIELD_SLOT; index++, row++) {
            if (row->card.id != 0) {
                Ov002_ComputeCardStats(side, index, &other);
                if (out[0][index] == 0) {
                    out[0][index] = Ov002_GetSlotRelationKind(&other, side, index, player, slot);
                }
                if (out[0][index] == 0) {
                    out[0][index] = Ov002_GetSlotRelationKind(&selected, player, slot, side, index);
                }
                if (Ov002_IsSlotTargetedBySlot(side, index, player, slot) != 0) {
                    out[0][index] |= 0x100;
                }
            }
        }
    }
}
