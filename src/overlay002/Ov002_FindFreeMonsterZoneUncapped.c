/* Ov002_FindFreeMonsterZoneUncapped: scan a fixed 5-entry table; return the first entry
 * for which Ov002_IsZoneFreeIncludingBattle(arg0, entry)!=0, else -1. */
extern int gOv002_FreeMonsterZoneOrder[];
extern int Ov002_IsZoneFreeIncludingBattle(int player, int slot);

int Ov002_FindFreeMonsterZoneUncapped(int arg0) {
    int i;
    for (i = 0; i < 5; i++) {
        int v = gOv002_FreeMonsterZoneOrder[i];
        if (Ov002_IsZoneFreeIncludingBattle(arg0, v) != 0)
            return v;
    }
    return -1;
}
