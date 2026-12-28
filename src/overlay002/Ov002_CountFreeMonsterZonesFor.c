extern int Ov002_CountFreeMonsterZones(int a);

int Ov002_CountFreeMonsterZonesFor(const void *unusedEffect, int player) {
    return Ov002_CountFreeMonsterZones(player);
}
