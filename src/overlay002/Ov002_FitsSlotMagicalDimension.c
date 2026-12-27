typedef struct {
    char pad0[2];
    unsigned short bit0 : 1;
    unsigned short pad1 : 15;
} S021ef92c;

extern int Ov002_CanTribute(int self, int player, int slot);
extern int func_ov002_021c1e44(S021ef92c *, int, int);
extern int Ov002_CountFreeMonsterZones(int);
extern int Ov002_IsZoneUsable(int side, int slot);

int Ov002_FitsSlotMagicalDimension(S021ef92c *p, int arg1, int arg2) {
    if (Ov002_CanTribute(p->bit0, arg1, arg2) == 0) {
        return 0;
    }
    if (func_ov002_021c1e44(p, arg1, arg2) != 0) {
        return 0;
    }
    if (Ov002_CountFreeMonsterZones(p->bit0) == 0) {
        if (p->bit0 != arg1) {
            return 0;
        }
        if (Ov002_IsZoneUsable(arg1, arg2) == 0) {
            return 0;
        }
    }
    return 1;
}
