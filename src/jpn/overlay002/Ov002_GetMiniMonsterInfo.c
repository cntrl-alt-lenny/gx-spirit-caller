#include "game/ov002_ai_cards.h"
#include "../game/ov002_field.h"

extern int gOv002_Duel_SlotFlags[];
extern int Card_IsMonster(int id);
extern char *Ov002_FindMiniMonsterInfo(int cardId);

char *Ov002_GetMiniMonsterInfo(int unused, int cardId, int allowFallback, int player, int slot) {
    int lookupId = cardId;

    if (Card_IsMonster(cardId) == 0) {
        if (player >= 0 && slot >= 0) {
            int *p = (int *)((char *)gOv002_Duel_SlotFlags + (player & 1) * (int)sizeof(Ov002Player) +
                    slot * (int)sizeof(Ov002Slot));
            if (((((unsigned)*p) >> 10) & 1) == 0) {
                lookupId = MAGICAL_HATS;
            }
        }
    }
    {
        char *result = Ov002_FindMiniMonsterInfo(lookupId);
        if (allowFallback == 0) {
            return result;
        }
        if (result != 0) {
            return result;
        }
    }
    {
        int fallbackId = (Card_IsMonster(lookupId) != 0) ? KURIBOH : MAGICAL_HATS;
        return Ov002_FindMiniMonsterInfo(fallbackId);
    }
}
