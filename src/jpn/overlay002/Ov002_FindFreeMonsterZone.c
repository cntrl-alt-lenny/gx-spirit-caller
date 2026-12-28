extern int Ov002_CountFreeMonsterZones(int player);
extern int Ov002_FindFreeMonsterZoneUncapped(int player);

int Ov002_FindFreeMonsterZone(int player) {
    if (Ov002_CountFreeMonsterZones(player) == 0) {
        return -1;
    }
    return Ov002_FindFreeMonsterZoneUncapped(player);
}
