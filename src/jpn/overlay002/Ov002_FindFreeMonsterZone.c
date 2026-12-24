/* Ov002_FindFreeMonsterZone: guard-then-delegate (16 band-callers). Returns -1 if
 * the Ov002_CountFreeMonsterZones slot count is zero, otherwise delegates to
 * Ov002_FindFreeMonsterZoneUncapped. arg0 is held across the guard call.
 */

extern int Ov002_CountFreeMonsterZones(int a);
extern int Ov002_FindFreeMonsterZoneUncapped(int a);

int Ov002_FindFreeMonsterZone(int arg0) {
    if (Ov002_CountFreeMonsterZones(arg0) == 0)
        return -1;
    return Ov002_FindFreeMonsterZoneUncapped(arg0);
}
