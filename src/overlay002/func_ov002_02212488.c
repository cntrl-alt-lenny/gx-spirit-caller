typedef unsigned short u16;
struct Self { u16 id; u16 player:1; u16 rest:15; };
struct State { char pad[0x5a8]; int mode; };
extern struct State data_ov002_022ce288;
extern void func_ov002_021ae400(int a, int b);
extern void Ov002_OpenCardList(int a, int b, int c, int d);
extern int *Ov002_GetChosenListCard(void);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_CanSpecialSummon(int a);
extern int func_ov002_0223f6c4(struct Self *self);
extern int Ov002_ListCards(int ctx, int card_id, int arg2);
extern void func_ov002_0227ac64(int a, int b, int c, int d, int e);
extern void func_ov002_0227adb8(int side, void *p, int c, int d);
int func_ov002_02212488(struct Self *self) {
    switch(data_ov002_022ce288.mode) {
    case 0x80:
        if (Ov002_CanSpecialSummon(self->player) == 0) return 0;
        if (Ov002_CountFreeMonsterZones(self->player) == 0) return 0;
        if (Ov002_ListCards(self->player, self->id, func_ov002_0223f6c4(self)) == 0) return 0;
        func_ov002_021ae400(self->player, 0x1a);
        return 0x7f;
    case 0x7f:
        Ov002_OpenCardList(self->player, 6, self->id, func_ov002_0223f6c4(self));
        return 0x7e;
    case 0x7e:
        if (self->id == 0x114a) {
            func_ov002_0227ac64(self->player, (int)Ov002_GetChosenListCard(), 1, 0, 0);
        } else {
            func_ov002_0227adb8(self->player, Ov002_GetChosenListCard(), 1, 0);
        }
        return 0;
    }
    return 0;
}

