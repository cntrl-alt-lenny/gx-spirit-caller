#include "game/card_ids.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_core.h"
#include "../game/ov002_slot_stats.h"

extern unsigned int Card_GetIcon(int id);
int Ov002_GetSlotRelationKind(Ov002CardStats *ctx, int side, int slot, int other, int index) {
    int nodeIndex = gOv002_Duel.players[side & 1].slots[slot].chain;
    while (nodeIndex) {
        Ov002Node *node = &gOv002_Duel.nodes[nodeIndex];
        int sourceSlot;
        int pair = (node->pair & 0xffff);
        int sourcePlayer = (u8)pair;
        sourceSlot = (u8)((u16)pair >> 8);
        nodeIndex = node->next;
        switch (node->kind) {
        case 10:
        case 11:
        case 12:
        case 13:
            if (other == sourcePlayer && index == sourceSlot) {
                return 1;
            }
            break;
        case 6:
        case 7:
            if (other == sourcePlayer && index == sourceSlot) {
                switch (Ov002_GetSlotCardId(sourcePlayer, sourceSlot)) {
                case 0x1280:
                case INVITATION_TO_A_DARK_SLEEP:
                case THE_UNHAPPY_GIRL:
                    return 4;
                case CASTLE_OF_DARK_ILLUSIONS:
                    return 5;
                case COMMON_SOUL:
                    if (node->parameter) {
                        return 5;
                    }
                    break;
                }
                if (Card_GetIcon(gOv002_Duel.players[sourcePlayer & 1].slots[sourceSlot].card.id) ==
                    4) {
                    return 2;
                } else {
                    return 6;
                }
            }
            break;
        }
    }
    if (slot < 5 && gOv002_Duel.players[side & 1].slots[slot].active) {
        u32 flags = gOv002_Duel.players[other & 1].slots[index].flags;
        u32 faceUp = gOv002_Duel.players[other & 1].slots[index].active;
        if ((faceUp & ~((flags >> 6) & 1)) & ~(((flags >> 1) | (flags >> 2)) & 1)) {
            if (index == 10) {
                if (Ov002_GetFieldSpellStatChanges(ctx, other, index, side, slot)) {
                    return 3;
                }
            } else {
                if (Ov002_GetStatChangesFromSourceSlot(ctx, other, index, side, slot)) {
                    return 5;
                }
                if (Ov002_IsCardActiveAt(other, index, DARK_DREADROUTE)) {
                    if (side != other || slot != index) {
                        return 5;
                    }
                }
            }
        }
    }
    return 0;
}
