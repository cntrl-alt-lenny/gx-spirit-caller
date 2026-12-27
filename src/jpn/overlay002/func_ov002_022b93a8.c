#include "game/ov002_ai_cards.h"
#include "../game/ov002_field.h"
#include "ov002_core.h"

extern int Card_IsMonster(int id);
extern int func_ov002_022bdd80(int cardId);
extern char data_ov002_022cf0cc[];

int func_ov002_022b93a8(int unused, int cardId, int allowFallback, int player, int slot) {
    int lookupId = cardId;

    if (Card_IsMonster(cardId) == 0) {
        if (player >= 0 && slot >= 0) {
            int playerOffset = (player & 1) * (int)sizeof(Ov002Player);
            unsigned int flags = *(unsigned int *)((char *)data_ov002_022cf0cc + playerOffset +
                    slot * (int)sizeof(Ov002Slot));
            if (!((flags >> 10) & 1)) {
                lookupId = MAGICAL_HATS;
            }
        }
    }
    int result = func_ov002_022bdd80(lookupId);
    if (allowFallback == 0) {
        return result;
    }
    if (result != 0) {
        return result;
    }
    return func_ov002_022bdd80(BLUE_EYES_WHITE_DRAGON_0FA7);
}
