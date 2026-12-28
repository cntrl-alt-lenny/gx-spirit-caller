#include "../game/ov002_tables.h"
extern int Ov002_CountActiveCards(int id);
extern int Ov002_CountFieldCardsIncludingBattle(int player);
extern int Ov002_IsZoneEmptyAndUsable(int player, int slot);

int Ov002_FindFreeSpellZone(int self) {
    int v;
    const int *table;
    int i;
    if (Ov002_CountActiveCards(0x16df) != 0) {
        if (Ov002_CountFieldCardsIncludingBattle(self) >= 5) {
            return -1;
        }
    }
    table = gOv002_SpellZoneSearchOrder;
    for (i = 0; i < 5; i++) {
        v = table[i];
        if (Ov002_IsZoneEmptyAndUsable(self, v + 5) != 0) {
            return v + 5;
        }
    }
    return -1;
}
