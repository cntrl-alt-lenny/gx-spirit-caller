/* Ov002_CanActivateSerialSpell: gate arg1 (null, field1_5<=10, field12_13==0,
 * bit0==self->b0, Card_GetType==0x16, Card_GetIcon==0), then
 * Ov002_CountHandExceptSource + Ov002_HasSendableHandCost gate on self, then defer to
 * Ov002_CanActivateWithDiscardCost(self, arg1) for the final 0/2 result. */

struct Arg02209728_F2 {
    unsigned short bit0 : 1;
    unsigned short field1_5 : 5;
    unsigned short _pad6_11 : 6;
    unsigned short field12_13 : 2;
    unsigned short _pad14_15 : 2;
};
struct Arg02209728 {
    unsigned short f0;
    struct Arg02209728_F2 f2;
};

struct Self02209728_F2 {
    unsigned short b0 : 1;
    unsigned short _rest : 15;
};
struct Self02209728_F4 {
    unsigned short _pad0_5 : 6;
    unsigned short field9 : 9;
    unsigned short _top : 1;
};
struct Self02209728 {
    unsigned short f0;
    struct Self02209728_F2 f2;
    struct Self02209728_F4 f4;
};

extern unsigned int Card_GetType(int id);
extern int Card_GetIcon(int id);
extern int Ov002_CountHandExceptSource(void *self, int b0);
extern int Ov002_HasSendableHandCost(unsigned int player, int remaining, unsigned int excluded,
                                unsigned int check, unsigned int kind);
extern int Ov002_CanActivateWithDiscardCost(void *effect, void *arg1);

int Ov002_CanActivateSerialSpell(struct Self02209728 *self, struct Arg02209728 *arg1) {
    int n;

    if (arg1 == 0) return 0;
    if (arg1->f2.field1_5 > 10) return 0;
    if (arg1->f2.field12_13 != 0) return 0;
    if (arg1->f2.bit0 != self->f2.b0) return 0;
    if (Card_GetType(arg1->f0) != 0x16) return 0;
    if (Card_GetIcon(arg1->f0) != 0) return 0;

    n = Ov002_CountHandExceptSource(self, self->f2.b0);
    if (Ov002_HasSendableHandCost(self->f2.b0, n, self->f4.field9, 0, 0) == 0) return 0;

    if (Ov002_CanActivateWithDiscardCost(self, arg1) != 0) return 2;
    return 0;
}
