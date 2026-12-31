#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"
#include "../game/ov002_effects.h"
#include "../game/ov002_slot_stats.h"
#include "../game/ov002_target_slot.h"

extern int Card_IsUnion(int id);

int Ov002_FitsSlotFormationUnion(Ov002Effect *self, int player, int idx) {
    switch (self->targets[2]) {
    case 1:
        if (Ov002_FitsSlotOwnFaceUpTargetByCardRule(self, player, idx) != 0) {
            Ov002Effect card = {0};
            int i;
            Ov002Slot *p;
            card.player = (u16)player;
            card.slot = (u16)idx;
            card.category = 3;
            card.id = Ov002_GetSlotCardId(player, idx);
            p = &gOv002_Duel.players[player & 1].slots[idx];
            card.copyFlags = (card.copyFlags & 0xffff803f) |
                             ((u32)(u16)(p->card.player + (p->card.index << 1)) << 23 >> 17);
            for (i = 0; i <= 4; i++) {
                if (i != idx && Ov002_FitsSlotEquipTarget(&card, player, i) != 0) {
                    return 1;
                }
            }
        }
        break;
    case 2: {
        int id;
        int j, i;
        if (self->player != player) {
            return 0;
        }
        if (idx < 5 || idx >= 10) {
            return 0;
        }
        id = gOv002_Duel.players[player & 1].slots[idx].card.id;
        if (id == 0) {
            return 0;
        }
        if (Card_IsUnion(id) == 0) {
            return 0;
        }
        if (Ov002_CanTargetSlot(self, player, idx) == 0) {
            return 0;
        }
        for (i = 0; i < 2; i++) {
            for (j = 0; j <= 4; j++) {
                int kind = Ov002_GetSlotLinkKind(i, j, player, idx);
                switch (kind) {
                case 10:
                case 11:
                    return 1;
                }
            }
        }
        break;
    }
    case 3: {
        int pair = Ov002_GetTargetSlot(self, 0);
        int side = (unsigned char)pair;
        int slot = (unsigned char)((u16)pair >> 8);
        if (player == side && idx != slot) {
            if (gOv002_Duel.players[player & 1].slots[idx].card.id != 0) {
                Ov002Effect card = {0};
                Ov002Slot *p;
                card.player = (u16)side;
                card.slot = (u16)slot;
                card.category = 3;
                card.id = Ov002_GetSlotCardId(side, slot);
                p = &gOv002_Duel.players[side & 1].slots[slot];
                card.copyFlags = (card.copyFlags & 0xffff803f) |
                                 ((u32)(u16)(p->card.player + (p->card.index << 1)) << 23 >> 17);
                return Ov002_FitsSlotEquipTarget(&card, player, idx);
            }
        }
        break;
    }
    }
    return 0;
}
