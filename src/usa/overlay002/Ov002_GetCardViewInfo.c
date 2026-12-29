#include "game/ov002_ai_cards.h"
#include "../game/ov002_field.h"
#include "../game/card_text.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_card_info.h"

#include "../game/card_monster.h"

CardMonster *Ov002_GetCardViewInfo(void *unused, int id, int allowFallback, int player, int slot) {
    CardMonster *result;

    if (Card_IsMonster(id) == 0 && player >= 0 && slot >= 0) {
        if (!((gOv002_Duel.players[player & 1].slots[slot].flags >> 10) & 1)) {
            id = MAGICAL_HATS;
        }
    }
    result = Ov002_FindCardViewInfo(id);
    if (allowFallback == 0) {
        return result;
    }
    if (result != 0) {
        return result;
    }
    return Ov002_FindCardViewInfo((Card_IsMonster(id) != 0) ? KURIBOH : MAGICAL_HATS);
}
