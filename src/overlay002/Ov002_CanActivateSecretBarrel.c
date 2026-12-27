typedef unsigned short u16;
struct S022061e0 { u16 f0; u16 b0 : 1; u16 rest : 15; };

extern char data_ov002_022cf178[];
extern int  Ov002_CountFieldCardsIncludingBattle(int player);

int Ov002_CanActivateSecretBarrel(struct S022061e0 *self) {
    int r = Ov002_CountFieldCardsIncludingBattle(1 - self->b0);
    int t = *(int *)(data_ov002_022cf178 + ((1 - self->b0) & 1) * 0x868);
    return (t + r) > 0;
}
