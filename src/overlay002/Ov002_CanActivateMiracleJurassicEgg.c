/* Ov002_CanActivateMiracleJurassicEgg: gates on two predicate calls fed self->flag0
 * (twice) and a 5-bit field (self->f2 bits 5:1), then a PerPlayerRowTable
 * event-count gate keyed by flag0, finally dispatching Ov002_CanActivateSpecialSummonWithFreeZone.
 */

typedef unsigned short u16;

struct Self0220d558 {
    u16 f0;
    u16 flag0 : 1;
    u16 field5 : 5;
    u16 _restpad : 10;
};

extern int Ov002_CanTribute(int self, int player, int slot);
extern int func_ov002_021b9e48(int player, int slot);
extern int Ov002_CanActivateSpecialSummonWithFreeZone(struct Self0220d558 *effect, int arg1);
extern char data_ov002_022cf17c[];

int Ov002_CanActivateMiracleJurassicEgg(struct Self0220d558 *self, int arg1)
{
    if (Ov002_CanTribute(self->flag0, self->flag0, self->field5) == 0) return 0;
    if (func_ov002_021b9e48(self->flag0, self->field5) == 0) return 0;

    int off = (self->flag0 & 1) * 0x868;
    if (*(int *)(data_ov002_022cf17c + off) == 0) return 0;

    return Ov002_CanActivateSpecialSummonWithFreeZone(self, arg1);
}
