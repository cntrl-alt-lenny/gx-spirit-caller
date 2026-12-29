#include "../game/ov002_effects.h"
#include "game/card_ids.h"
#include "../game/ov002_slot_effects.h"
#include "../game/ov002_slot_stats.h"

/* A removed card whose value has this in its low byte holds a monster zone: the player is in
 * the low nibble of the high byte, the slot in the high one. */
enum { HOLDS_ZONE = 0x40 };

extern char gOv002_Duel_PlayerEffectHead[];

/* For Ground Collapse and Ojama King the counter is a mask
 * of closed monster zones, for Seismic Shockwave one of closed Spell/Trap zones. */
int Ov002_IsZoneUsable(int player, int slot) {
    u16 next;
    int i, sourcePlayer, sourceSlot, id;
    u32 count;
    int j;
    Ov002Player *state;
    u16 value;
    char *row;
    u32 flags;

    Ov002Node *node;
    if (slot <= LAST_MONSTER_SLOT) {
        int bit = slot + (player << 4);
        for (i = 0; i < 2; i++) {
            state = &DUEL.players[i & 1];
            next = state->slots[PLAYER_EFFECTS].chain;
            while (next) {
                node = &gOv002_Duel_EffectNodes[next];
                next = node->next;
                if (node->kind == FIRST_LINK_KIND) {
                    sourcePlayer = (u8)node->source;
                    sourceSlot = (u8)(node->source >> 8);
                    id = Ov002_GetSlotCardId(sourcePlayer, sourceSlot);
                    switch (id) {
                    case GROUND_COLLAPSE:
                    case OJAMA_KING:
                        row = (char *)&DUEL.players[sourcePlayer & 1] +
                                sourceSlot * (int)sizeof(Ov002Slot);
                        if (CURSOR_SLOT(row).counter & (1 << bit)) {
                            flags = CURSOR_SLOT(row).flags;
                            if (EFFECT_ACTIVE(CURSOR_SLOT(row).faceUp, flags)) {
                                return 0;
                            }
                        }
                        break;
                    }
                }
            }
            count = state->removedCount;
            for (j = 0; j < count; j++) {
                value = state->removedValues[j];
                if ((u8)value == HOLDS_ZONE) {
                    int packedLocation = (u8)(value >> 8);
                    if (player == ((u32)(packedLocation & 0xf) % 2) &&
                            slot == (u8)((packedLocation & 0xf0) >> 4)) {
                        return 0;
                    }
                }
            }
        }
    } else {
        int y, location, x;

        next = gOv002_Duel.players[(1 - player) & 1].slots[PLAYER_EFFECTS].chain;
        while (next) {
            node = &gOv002_Duel_EffectNodes[next];
            next = node->next;
            if (node->kind == FIRST_LINK_KIND) {
                value = node->source;
                sourcePlayer = (u8)value;
                sourceSlot = (u8)(value >> 8);
                id = DUEL.players[sourcePlayer & 1].slots[sourceSlot].card.id;
                switch (id) {
                case SEISMIC_SHOCKWAVE:
                    if (DUEL.players[sourcePlayer & 1].slots[sourceSlot].counter &
                            (1 << (slot + 16))) {
                        u16 faceUp = DUEL.players[sourcePlayer & 1].slots[sourceSlot].faceUp;
                        flags = DUEL.players[sourcePlayer & 1].slots[sourceSlot].flags;
                        if (EFFECT_ACTIVE(faceUp, flags)) {
                            return 0;
                        }
                    }
                    break;
                }
            }
        }
        location = (u16)((u8)player | ((u8)slot << 8));
        for (x = 0; x < 2; x++) {
            for (y = 0; y <= LAST_MONSTER_SLOT; y++) {
                if (Ov002_IsTrapMonster(x, y)) {
                    if (location == Ov002_GetSlotEffectValue(x, y, EFFECT_KEY_TRAP_MONSTER_RESERVATION)) {
                        return 0;
                    }
                }
            }
        }
    }
    return 1;
}
