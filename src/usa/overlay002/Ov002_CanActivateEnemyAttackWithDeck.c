typedef unsigned short u16;
struct S0220e108 { u16 f0; u16 bit0:1; u16 rest:15; };
extern char data_ov002_022cf09c[];
extern int Ov002_CanActivateOnOpposingAttack(struct S0220e108 *effect, int arg1);
int Ov002_CanActivateEnemyAttackWithDeck(struct S0220e108 *self, int arg1) {
    unsigned int v = *(unsigned int *)(data_ov002_022cf09c + (self->bit0 & 1) * 0x868);
    if (v == 0) return 0;
    return Ov002_CanActivateOnOpposingAttack(self, arg1);
}
