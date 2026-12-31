#include "../game/ov002_effect.h"
#include "game/ov002_ai_cards.h"
#include "game/ov002_command_ids.h"
#include "../game/ov002_events.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_slot_effects.h"
#include "../game/ov002_slot_stats.h"

#include "../game/ov002_duel.h"

union PayloadWord {
    Ov002SummonEvent b;
    u32 bits;
};

extern int Card_GetFlipKind(int id);
extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effectKey,
                                     int kindAndParameter, unsigned short value);

/* A zero source ID marks a manual change. A zero minimum suppresses Flip Effects. */
int Ov002_QueueChangePosition(int player, int idx, int toggleFace, int minFlipKind, int sourceId,
                              int other) {
    int id = Ov002_GetSlotCardId(player, idx);
    int wasFaceUp, wasInAttackPosition, battlePosition;
    union PayloadWord payload;
    if (idx >= 5) {
        return 0;
    }
    if (id != 0) {
        battlePosition = gOv002_Duel.players[player & 1].slots[idx].battlePosition;
        wasFaceUp = gOv002_Duel.players[player & 1].slots[idx].faceUp;
        wasInAttackPosition = battlePosition == 0;
        payload.b.player = player;
        payload.b.slot = idx;
        payload.b.position = wasInAttackPosition;
        payload.b.faceUp = wasFaceUp ^ toggleFace;
        payload.b.copy = gOv002_Duel.players[player & 1].slots[idx].card.index * 2 +
                         gOv002_Duel.players[player & 1].slots[idx].card.player;
        payload.b.opposingSide = other;
        payload.b.flag17 = 0;
        if (minFlipKind != 0) {
            minFlipKind = minFlipKind <= Card_GetFlipKind(id);
        }
        Ov002_QueueCommand((player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_CHANGE_POSITION, idx,
                           toggleFace, sourceId == 0);
        if (sourceId == 0) {
            Ov002_QueueSetSlotFlag(player, idx, 0x15, 1);
        }
        if ((toggleFace == 0 && wasFaceUp != 0) || (toggleFace != 0 && wasFaceUp == 0)) {
            if (!wasInAttackPosition) {
                if (id == CRASS_CLOWN) {
                    Ov002_TryTriggerEffect(((((u32)player << 31) & 0x80000000) | 0x6200000) |
                                                   0x10000000 | ((idx << 16) & 0x1f0000) | (u16)id,
                                           (u16)payload.b.copy, payload.bits);
                }
            } else {
                switch (id) {
                case DREAM_CLOWN:
                case 0x1048:
                case 0x1197:
                case 0x1868:
                    Ov002_TryTriggerEffect(((((u32)player << 31) & 0x80000000) | 0x6200000) |
                                                   0x10000000 | ((idx << 16) & 0x1f0000) | (u16)id,
                                           (u16)payload.b.copy, payload.bits);
                    break;
                }
            }
        }
        if (minFlipKind && toggleFace != 0 && wasFaceUp == 0 && Card_GetFlipKind(id) != 0) {
            if ((id == 0x1174 || id == 0x133b) && Ov002_CountActiveCards(ROYAL_COMMAND) == 0) {
                Ov002_QueueAddSlotEffect(player, idx, 0x1174, 2, 0);
            }
            gOv002_Duel.players[player & 1].slots[idx].faceUp = 1;
            Ov002_TryTriggerEffect(((((u32)player << 31) & 0x80000000) | 0x6200000) | 0x10000000 |
                                           ((idx << 16) & 0x1f0000) | (u16)id,
                                   (u16)payload.b.copy, payload.bits);
            gOv002_Duel.players[player & 1].slots[idx].faceUp = 0;
        }
        if (wasInAttackPosition) {
            int current = gOv002_Duel.players[player & 1].slots[idx].chain;
            if (current != 0) {
                do {
                    Ov002Node *node = &gOv002_Duel.nodes[current];
                    current = node->next;
                    if (node->kind < 6 && node->pair == GUARD_PENALTY) {
                        Ov002_QueueAddPlayerEffect(node->value, GUARD_PENALTY, 1, 0);
                    }
                } while (current != 0);
            }
            Ov002_QueueRemoveSlotEffect(player, idx, GUARD_PENALTY, 1);
        }
        if (toggleFace != 0 && wasFaceUp != 0) {
            Ov002_RecordEvent(9, payload.bits);
        } else {
            Ov002_RecordEvent(11, payload.bits);
        }
        return 1;
    }
    return 0;
}
