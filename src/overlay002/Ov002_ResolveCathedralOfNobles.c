struct Card { unsigned short id; unsigned short side : 1; unsigned short rest : 15; };
struct State { char pad[0x5a8]; int mode; };
extern struct State data_ov002_022ce288;
extern void func_ov002_021ae400(int a, int b);
extern void Ov002_OpenCardList(int a, int b, int c, int d);
extern int *Ov002_GetChosenListCard(void);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_CanSpecialSummon(int a);
extern void Ov002_QueueSetHandOpen(int self_thing, int arg1);
extern void Ov002_QueueDeckShuffle(int arg0);
extern int Ov002_ListCards(int ctx, int card_id, int arg2);
extern void func_ov002_0226b054(int arg0);
extern void func_ov002_0227adb8(int side, void *p, int c, int d);
int Ov002_ResolveCathedralOfNobles(struct Card *self) {
    switch (data_ov002_022ce288.mode) {
    case 0x80:
        if (Ov002_CountFreeMonsterZones(self->side) == 0) return 0;
        if (Ov002_CanSpecialSummon(self->side) == 0) return 0;
        if (Ov002_ListCards(self->side, self->id, 0) == 0) {
            func_ov002_021ae400(self->side, 0xd);
            return 0x6e;
        } else {
            func_ov002_021ae400(self->side, 0x11d);
            return 0x7f;
        }
    case 0x7f:
        Ov002_OpenCardList(self->side, 6, self->id, 0);
        return 0x7e;
    case 0x7e:
        func_ov002_0227adb8(self->side, Ov002_GetChosenListCard(), 1, 0);
        return 0x64;
    case 0x6e:
        Ov002_QueueSetHandOpen(self->side, 1);
        return 0x6d;
    case 0x6d:
        func_ov002_0226b054(1 - self->side);
        return 0x6c;
    case 0x6c:
        Ov002_QueueSetHandOpen(self->side, 0);
        return 0x64;
    case 0x64:
        Ov002_QueueDeckShuffle(self->side);
        return 0;
    }
    return 0;
}

