/* Ov002_ResolveAnte: duel-progress state tick, dispatch on
 * data_ov002_022ce1a8+0x5a8 (0x7e/0x7f/0x80), sibling of
 * Ov002_ResolveDarkWorldLightning/func_ov002_02226f7c/Ov002_ResolveCallOfTheMummy (same
 * state field, same self struct shape: u16 f0 @0, bit0:1 bitfield @2).
 * Case order mirrors the .s comparison chain (0x7e, 0x7f, 0x80) per S-2.
 */
typedef unsigned short u16;

struct S {
    u16 f0;
    u16 bit0 : 1;
    u16 rest : 15;
    u16 _pad4[2];
    u16 f8;
    u16 fA;
};

extern char data_ov002_022ce1a8[];
extern char data_ov002_022d0d8c[];

extern int Ov002_CanActivateEffect(struct S *self, int arg1);
extern void func_ov002_0226aec4(int arg0, int arg1);
extern void Ov002_QueueShowHandCard(int arg0, int arg1);
extern int func_ov002_021c37e4(int flag, int field);
extern void func_ov002_021e2a4c(void);
extern int Ov002_DealEffectDamage(void *self, int flag, int val);
extern int Ov002_GetCardWordByCopy(u16 arg);
extern void Ov002_SendHandCardToGrave(int a, int b, int c);
extern void func_ov002_021e2b6c(void);

int Ov002_ResolveAnte(struct S *self, int arg1) {
    switch (*(int *)(data_ov002_022ce1a8 + 0x5a8)) {
    case 0x80:
        if (Ov002_CanActivateEffect(self, arg1) == 0) return 0;
        func_ov002_0226aec4(self->bit0, self->f0);
        return 0x7f;
    case 0x7f:
        self->f8 = *(u16 *)(data_ov002_022d0d8c + 0xb2);
        func_ov002_0226aec4(1 - self->bit0, self->f0);
        return 0x7e;
    case 0x7e: {
        int r6, r5;
        self->fA = *(u16 *)(data_ov002_022d0d8c + 0xb2);
        Ov002_QueueShowHandCard(self->bit0, self->f8);
        Ov002_QueueShowHandCard(1 - self->bit0, self->fA);
        r6 = func_ov002_021c37e4(self->bit0, self->f8);
        r5 = func_ov002_021c37e4(1 - self->bit0, self->fA);
        func_ov002_021e2a4c();
        if (r6 > r5) {
            int result;
            Ov002_DealEffectDamage(self, 1 - self->bit0, 1000);
            result = Ov002_GetCardWordByCopy(self->fA);
            Ov002_SendHandCardToGrave(1 - self->bit0, result, 0);
        } else if (r6 < r5) {
            int result;
            Ov002_DealEffectDamage(self, self->bit0, 1000);
            result = Ov002_GetCardWordByCopy(self->f8);
            Ov002_SendHandCardToGrave(self->bit0, result, 0);
        }
        func_ov002_021e2b6c();
        break;
    }
    }
    return 0;
}
