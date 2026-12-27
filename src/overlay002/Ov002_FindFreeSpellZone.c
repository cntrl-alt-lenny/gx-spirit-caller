extern int Ov002_CountActiveCards(int id);
extern int Ov002_CountFieldCardsIncludingBattle(int player);
extern int Ov002_IsZoneEmptyAndUsable(int self, int val);
extern int data_ov002_022bdfd8[];

int Ov002_FindFreeSpellZone(int self) {
    int v;
    int *table;
    int i;
    if (Ov002_CountActiveCards(0x16df) != 0) {
        if (Ov002_CountFieldCardsIncludingBattle(self) >= 5) {
            return -1;
        }
    }
    table = data_ov002_022bdfd8;
    for (i = 0; i < 5; i++) {
        v = table[i];
        if (Ov002_IsZoneEmptyAndUsable(self, v + 5) != 0) {
            return v + 5;
        }
    }
    return -1;
}
