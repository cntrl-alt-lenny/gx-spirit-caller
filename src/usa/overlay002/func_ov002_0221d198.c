struct Card {
    unsigned short id;
    unsigned short player : 1;
    unsigned short rest : 15;
};
extern struct { char pad[0x5a8]; int state; } data_ov002_022ce1a8;
extern void func_ov002_021ae320(int a, int b);
extern void Ov002_OpenCardList(int a, int b, int c, int d);
extern int *Ov002_GetChosenListCard(void);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_CanSpecialSummon(int a);
extern void Ov002_QueueDeckShuffle(int arg0);
extern int func_ov002_0223f5dc(struct Card *a);
extern int Ov002_ListCards(int ctx, int card_id, int arg2);
extern void func_ov002_0226af64(int arg0);
extern void func_ov002_0227acc8(int side, void *p, int c, int d);

int func_ov002_0221d198(struct Card *a, int unused1) {
    int v;
    int *p;
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        if (Ov002_CanSpecialSummon(a->player) == 0) return 0;
        if (Ov002_CountFreeMonsterZones(a->player) == 0) return 0;
        if (a->id == 0x140b || a->id == 0x1a98) {
            if (func_ov002_0223f5dc(a) == 0) return 0;
        }
        v = func_ov002_0223f5dc(a);
        if (Ov002_ListCards(a->player, a->id, v) == 0) {
            func_ov002_021ae320(a->player, 0xd);
            return 0x6e;
        } else {
            func_ov002_021ae320(a->player, 0x30);
            return 0x7f;
        }
    case 0x7f:
        v = func_ov002_0223f5dc(a);
        Ov002_OpenCardList(a->player, 6, a->id, v);
        return 0x7e;
    case 0x7e:
        p = Ov002_GetChosenListCard();
        func_ov002_0227acc8(a->player, p, 1, a->id << 16);
        return 0x64;
    case 0x6e:
        func_ov002_0226af64(1 - a->player);
        return 0x64;
    case 0x64:
        Ov002_QueueDeckShuffle(a->player);
        return 0;
    }
    return 0;
}
