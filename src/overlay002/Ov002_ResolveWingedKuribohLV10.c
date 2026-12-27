typedef unsigned short u16;
typedef struct Card {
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
} Card;
extern int Ov002_GetSlotBaseAttack(int a, int b);
extern int Ov002_DestroySlots(int a, int b);
extern int Ov002_DealEffectDamage(Card *card, int side, int amount);
extern void func_ov002_021e2b3c(void);
extern void func_ov002_021e2c5c(void);
extern int Ov002_GetFittingSlots(void *effect);
int Ov002_ResolveWingedKuribohLV10(Card *self) {
    int i, j;
    int total = 0;
    int mask;
    func_ov002_021e2b3c();
    mask = Ov002_DestroySlots((int)self, Ov002_GetFittingSlots(self));
    for (i = 0; i < 2; i++) {
        for (j = 0; j <= 4; j++) {
            if (mask & (1 << (j + i * 16)))
                total += Ov002_GetSlotBaseAttack(i, j);
        }
    }
    Ov002_DealEffectDamage(self, 1 - self->side, total);
    func_ov002_021e2c5c();
    return 0;
}

