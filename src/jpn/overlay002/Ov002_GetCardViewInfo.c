#include "game/ov002_ai_cards.h"
#include "../game/ov002_field.h"

#include "../game/card_monster.h"

extern char gOv002_Duel_SlotFlags[];
extern int Card_IsMonster(int id);
extern CardMonster *Ov002_FindCardViewInfo(int cardId);

CardMonster *Ov002_GetCardViewInfo(void *unused, int id, int allowFallback, int player, int slot) {
    CardMonster *result;

    if (Card_IsMonster(id) == 0 && player >= 0 && slot >= 0) {
        if (!((*(unsigned int *)(gOv002_Duel_SlotFlags + (player & 1) * (int)sizeof(Ov002Player) +
                slot * (int)sizeof(Ov002Slot)) >> 10) & 1)) {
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
