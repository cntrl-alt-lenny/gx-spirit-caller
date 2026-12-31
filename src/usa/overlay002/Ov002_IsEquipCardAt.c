#include "game/card_ids.h"
#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"
#include "../game/card_text.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_slot_stats.h"

extern unsigned int Card_GetIcon(int id);
int Ov002_IsEquipCardAt(int player, int slot, int cardId) {
    if (cardId == 0) {
        return 0;
    }
    if (slot >= 5 && slot < FIELD_SLOT) {
        if (Card_IsMonster(cardId)) {
            return 1;
        }
    }
    if (Card_GetIcon(cardId) == 3) {
        if (slot <= 4) {
            return 0;
        }
        if (slot > FIELD_SLOT) {
            return 1;
        }
        return gOv002_Duel.players[player & 1].slots[slot].faceUp != 0;
    }
    switch (cardId) {
    case KUNAI_WITH_CHAIN: case METALMORPH: case 0x13ea: case BLAST_WITH_CHAIN:
    case HERO_RING: case D_SHIELD: case D_CHAIN:
        if (slot >= 5 && slot < FIELD_SLOT) {
            if (gOv002_Duel.players[player & 1].slots[slot].faceUp) {
                if (!(((gOv002_Duel.players[player & 1].slots[slot].flags >> 1) |
                        (gOv002_Duel.players[player & 1].slots[slot].flags >> 2)) & 1)) {
                    return 1;
                }
            }
        }
        break;
    }
    return 0;
}
