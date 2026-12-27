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
extern int Ov002_DestroySlots(int a, int b);
extern int Ov002_DealEffectDamage(Card *card, int side, int amount);
extern void func_ov002_021e2b3c(void);
extern void func_ov002_021e2c5c(void);
extern int Ov002_ResolveDestroyByExtremeStat(Card *effect, int arg1);
extern struct { char pad[0x5a8]; int state; int value; } data_ov002_022ce288;
int Ov002_ResolveChthonianBlast(Card *card, int arg1) {
    int result;
    if (data_ov002_022ce288.state != 0x78)
        return Ov002_ResolveDestroyByExtremeStat(card, arg1);
    func_ov002_021e2b3c();
    Ov002_DestroySlots((int)card, data_ov002_022ce288.value);
    Ov002_DealEffectDamage(card, 1 - card->side, (unsigned)card->pad[1] >> 1);
    result = Ov002_DealEffectDamage(card, card->side, (unsigned)card->pad[1] >> 1);
    func_ov002_021e2c5c();
    return 0;
}

