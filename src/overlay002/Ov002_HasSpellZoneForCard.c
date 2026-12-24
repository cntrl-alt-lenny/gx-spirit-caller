#include "ov002_core.h"

extern int Card_GetIcon(int a);
extern int Ov002_CountActiveCards(int a);
extern int Ov002_CountFieldCardsIncludingBattle(int player);
extern int Ov002_FindFreeSpellZone(int player);

int Ov002_HasSpellZoneForCard(int player, int arg1) {
    if (Card_GetIcon(arg1) == 2) {
        if (Ov002_CountActiveCards(0x16df) != 0) {
            int id = ((struct Ov002Slot *)((char *)data_ov002_022cf16c + (player & 1) * 0x868 + 0xf8))->id;
            if (id == 0 && Ov002_CountFieldCardsIncludingBattle(player) >= 5) {
                return 0;
            }
        }
        return 1;
    }
    return Ov002_FindFreeSpellZone(player) >= 0;
}
