#include "game/ov002_ai_cards.h"
#include "../game/ov002_field.h"
#include "../game/card_text.h"
#include "../game/ov002_mini_monster.h"
#include "../game/ov002_battle.h"

char *Ov002_GetMiniMonsterInfo(int unused, int cardId, int allowFallback, int player, int slot) {
    int lookupId = cardId;

    if (Card_IsMonster(cardId) == 0) {
        if (player >= 0 && slot >= 0) {
            if (((FLAGS(PLAYER_OFFSET(player), slot) >> 10) & 1) == 0) {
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
