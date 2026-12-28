typedef unsigned short u16;
struct Sdb0 { u16 f0; u16 bit0:1; u16 b1_5:5; u16 rest:10; };
extern char gOv002_Duel_BattlePosition[];
struct Ov002Effect;
extern int Ov002_CanActivateOncePerTurn(struct Sdb0 *effect, struct Ov002Effect *arg);
int Ov002_CanActivateOnceInAttackPosition(struct Sdb0 *self, struct Ov002Effect *arg) {
    if (*(u16 *)(gOv002_Duel_BattlePosition + (self->bit0 & 1) * 0x868 + self->b1_5 * 0x14) != 0) return 0;
    return Ov002_CanActivateOncePerTurn(self, arg);
}
