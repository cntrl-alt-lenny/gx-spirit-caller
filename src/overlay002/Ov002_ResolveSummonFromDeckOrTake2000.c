/* After Ov002_ResolveSummonFilteredDeckChoice, a zero result and a zero field at offset 14 cause
 * 2000 damage. */

typedef unsigned short u16;

struct Self { u16 f0; u16 b0 : 1; u16 : 15; };

extern char data_ov002_022ce288[];
extern int Ov002_ResolveSummonFilteredDeckChoice(struct Self *effect, int);
extern int Ov002_DealEffectDamage(struct Self *card, int side, int amount);

int Ov002_ResolveSummonFromDeckOrTake2000(struct Self *self, int arg1)
{
    int result;

    result = Ov002_ResolveSummonFilteredDeckChoice(self, arg1);
    if (*(int *)(data_ov002_022ce288 + 0x5a8) == 0x7e)
        *(u16 *)((char *)self + 0xe) = 1;
    if (result == 0 && *(u16 *)((char *)self + 0xe) == 0)
        Ov002_DealEffectDamage(self, self->b0, 0x7d0);
    return result;
}
