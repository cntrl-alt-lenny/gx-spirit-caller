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
extern int func_ov002_021de318(int a, int b);
extern int func_ov002_021df728(Card *card, int side, int amount);
extern void func_ov002_021e2a4c(int unused0);
extern void func_ov002_021e2b6c(int unused0);
extern int func_ov002_02216090(Card *card, int arg1);
extern struct { char pad[0x5a8]; int state; int value; } data_ov002_022ce1a8;
int func_ov002_022341e0(Card *card, int arg1) {
    int result;
    if (data_ov002_022ce1a8.state != 0x78)
        return func_ov002_02216090(card, arg1);
    func_ov002_021e2a4c((int)card);
    func_ov002_021de318((int)card, data_ov002_022ce1a8.value);
    func_ov002_021df728(card, 1 - card->side, (unsigned)card->pad[1] >> 1);
    result = func_ov002_021df728(card, card->side, (unsigned)card->pad[1] >> 1);
    func_ov002_021e2b6c(result);
    return 0;
}

