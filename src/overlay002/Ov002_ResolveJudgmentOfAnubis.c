typedef unsigned short u16;
struct Card {
    u16 id;
    u16 side : 1;
    u16 unused2 : 13;
    u16 flipped : 1;
    u16 unused3 : 1;
    u16 unused4 : 5;
    u16 active : 1;
    u16 unused5 : 10;
    u16 pad[9];
    u16 effect;
    u16 owner : 1;
    u16 unused6 : 15;
};
struct Self022101c4Arg;
struct State { char pad[0x5a8]; int mode; };
struct Scratch { char pad[0xd44]; int ready; char pad2[0x28]; int a, b, c; };
extern struct State data_ov002_022ce288;
extern struct Scratch data_ov002_022d016c;
extern int data_ov002_022cd744[];
extern int Ov002_ResolveNegateAndDestroyEffect(int effect, struct Self022101c4Arg *previous);
extern int Ov002_CountSlotsWhere(void *effect, int (*test)());
extern int Ov002_FitsSlotOpposingFaceUpGroupEffect(struct Card *effect, int player, int slot);
extern int Ov002_AskYesNo(int text);
extern void Ov002_StartKind10SlotSelection(int player, int selectionCard, int filter);
extern int Ov002_IsTargetPicked(void);
extern void func_ov002_021e2b3c(void);
extern int Ov002_DestroySlot(int arg0, int arg1, int arg2);
extern int Ov002_GetSlotAttack(int a, int b);
extern int Ov002_DealEffectDamage(struct Card *card, int side, int amount);
extern void func_ov002_021e2c5c(void);
int Ov002_ResolveJudgmentOfAnubis(struct Card *self, struct Self022101c4Arg *arg, int unused, int d) {
    int c, b, a;
    switch (data_ov002_022ce288.mode) {
    case 0x80:
        Ov002_ResolveNegateAndDestroyEffect((int)self, arg);
        return 0x7f;
    case 0x7f:
        if (Ov002_CountSlotsWhere(self, Ov002_FitsSlotOpposingFaceUpGroupEffect) == 0) return 0;
        if (data_ov002_022cd744[self->side] == 1) {
            data_ov002_022d016c.ready = 1;
        } else {
            Ov002_AskYesNo(0x68);
        }
        return 0x7e;
    case 0x7e:
        if (data_ov002_022d016c.ready == 0) return 0;
        Ov002_StartKind10SlotSelection(self->side, self->id, (int)Ov002_FitsSlotOpposingFaceUpGroupEffect);
        return 0x7d;
    case 0x7d:
        if (Ov002_IsTargetPicked() == 0) return 0x7f;
        a = data_ov002_022d016c.a;
        b = data_ov002_022d016c.b;
        c = data_ov002_022d016c.c;
        func_ov002_021e2b3c();
        Ov002_DestroySlot((int)self, a, b + c);
        Ov002_DealEffectDamage(self, 1 - self->side, Ov002_GetSlotAttack(a, b + c));
        func_ov002_021e2c5c();
        return 0;
    }
    return 0;
}



