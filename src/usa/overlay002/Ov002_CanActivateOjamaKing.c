typedef unsigned short u16;
struct S02208fc0 { u16 f0; u16 bit0:1; u16 rest:15; };
extern int Ov002_IsZoneFreeIncludingBattle(int player, int slot);
int Ov002_CanActivateOjamaKing(struct S02208fc0 *self) {
    int i;
    for (i = 0; i <= 4; i++) {
        if (Ov002_IsZoneFreeIncludingBattle(1 - self->bit0, i) != 0) return 1;
    }
    return 0;
}
