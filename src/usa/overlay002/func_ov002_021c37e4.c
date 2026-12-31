#include "game/ov002_extra_cards.h"
#include "game/card_ids.h"
#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_slot_effects.h"
#include "../game/ov002_slot_stats.h"

extern unsigned int Card_GetLevel(int id);
int Ov002_GetHandCardLevel(int side, int copy) {
    int i;
    int temp;
    int value;
    int id;
    Ov002Player *slot;
    id = gOv002_Duel.records[copy].id;
    value = Card_GetLevel(id);
    if (value == 0) {
        return 0;
    }
    temp = Ov002_GetCopyEffectValue(copy, LEVEL_CONVERSION_LAB);
    if (temp > 0) {
        value = temp;
    }
    if (Ov002_CardHasAttribute(id, 3) != 0) {
        i = 0;
        do {
            slot = &gOv002_Duel.players[i & 1];
            if (slot->slots[FIELD_SLOT].card.id == A_LEGENDARY_OCEAN &&
                    (slot->slots[FIELD_SLOT].active &
                    ~((slot->slots[FIELD_SLOT].flags >> 6) & 1) &
                    ~(((slot->slots[FIELD_SLOT].flags >> 1) | (slot->slots[FIELD_SLOT].flags >>
                    2)) & 1)) != 0) {
                if (Ov002_IsCurrentFieldSpell(slot->slots[FIELD_SLOT].card.id) != 0) {
                    value--;
                    if (value < 1) {
                        value = 1;
                    }
                }
            }
        } while (++i < 2);
    }
    temp = Ov002_CountSlotEffects(side, PLAYER_EFFECTS, COST_DOWN);
    if (temp != 0) {
        value -= temp * 2;
        if (value < 1) {
            value = 1;
        }
    }
    return value;
}
