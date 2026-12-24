/* Ov002_CountTributableMonstersExcept: if Ov002_CountActiveCards(0x13f2) is already active,
 * bail with 0. Otherwise walk both players' 5 Ov002Slot sub-rows
 * (0x868/player, 0x14/slot, base +0x30); for every occupied slot whose
 * packed (player | slot<<8) doesn't equal excludeKey, sum
 * Ov002_CanTribute(self, player, slot).
 */
#include "ov002_core.h"

extern char data_ov002_022cf16c[];
extern int Ov002_CountActiveCards(int code);
extern int Ov002_CanTribute(int arg0, int arg1, int arg2);

int Ov002_CountTributableMonstersExcept(int self, int excludeKey) {
    int player;
    int slot;
    int sum;
    char *p;

    sum = 0;
    if (Ov002_CountActiveCards(0x13f2) > 0) {
        return sum;
    }

    for (player = 0; player < 2; player++) {
        p = (char *)data_ov002_022cf16c + (player & 1) * 0x868 + 0x30;
        for (slot = 0; slot < 5; slot++, p += 20) {
            if (((struct Ov002Slot *)p)->id == 0) continue;
            if (excludeKey == (u16)((u8)player | ((u8)slot << 8))) continue;
            sum += Ov002_CanTribute(self, player, slot);
        }
    }
    return sum;
}
