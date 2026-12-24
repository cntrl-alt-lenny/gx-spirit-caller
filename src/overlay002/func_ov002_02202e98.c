/* func_ov002_02202e98: C-39d Ov002_CanSpecialSummon predicate — bail if the f2 6-bit field
 * is 0x23 or Ov002_CountActiveCards(0x13f2) is positive, else report Ov002_CanSpecialSummon(bit0).
 * */

struct Func02202e98F2 {
    unsigned short bit0 : 1;
    unsigned short pad1 : 5;
    unsigned short field6 : 6;
    unsigned short rest : 4;
};

struct Func02202e98Self {
    unsigned short pad0;
    struct Func02202e98F2 f2;
};

extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_CountActiveCards(int code);

int func_ov002_02202e98(struct Func02202e98Self *self) {
    if (self->f2.field6 == 0x23)
        return 0;
    if (Ov002_CountActiveCards(0x13f2) > 0)
        return 0;
    return Ov002_CanSpecialSummon(self->f2.bit0) != 0;
}
