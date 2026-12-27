typedef unsigned short u16;
struct S02206490 { u16 f0; u16 bit0:1; u16 rest:15; };
extern char data_ov002_022cf09c[];
extern int Ov002_CanActivateSpendOwnSpellCounters(struct S02206490 *effect, int arg1);
int Ov002_CanActivateRoyalMagicalLibrary(struct S02206490 *self, int arg1) {
    unsigned int v = *(unsigned int *)(data_ov002_022cf09c + (self->bit0 & 1) * 0x868);
    if (v < 1) return 0;
    return Ov002_CanActivateSpendOwnSpellCounters(self, arg1);
}
