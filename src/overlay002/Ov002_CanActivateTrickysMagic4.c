typedef unsigned short u16;
struct S0220919c { u16 f0; u16 bit0:1; u16 idx:5; u16 rest:10; };
extern int Ov002_CountMonsters(int a);
extern int Ov002_CountFreeMonsterZones(int a);
extern int func_ov002_021c23ac(int player, int index);
extern int Ov002_CanSpecialSummon(int a);
extern int func_ov002_021ca3f0(int a, int b);
int Ov002_CanActivateTrickysMagic4(struct S0220919c *self) {
    if (!func_ov002_021c23ac(self->bit0, self->idx)) return 0;
    if (!Ov002_CanSpecialSummon(self->bit0)) return 0;
    if (!func_ov002_021ca3f0(self->bit0, 0x1815)) return 0;
    if (Ov002_CountMonsters(1 - self->bit0)) {
        int a = Ov002_CountMonsters(1 - self->bit0);
        int b = Ov002_CountFreeMonsterZones(self->bit0);
        return a <= b + 1;
    }
    return 0;
}
