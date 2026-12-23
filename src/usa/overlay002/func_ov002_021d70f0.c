extern void *func_ov002_021c9310(int player, int kind, int extra);
extern void func_ov002_021d46ac(unsigned short a0, unsigned short a1, unsigned short a2, unsigned short a3);
extern void func_ov002_02244efc(int a, unsigned int b);
typedef struct { unsigned int id:13; unsigned int flag:1; unsigned int pad:8; unsigned int value:8; unsigned int rest:2; } Card;
void func_ov002_021d70f0(int player, int index, unsigned int flag) {
    Card *card = func_ov002_021c9310(player, 11, index);
    int side = card->flag;
    int id = side + (card->value << 1);
    int enabled = !flag;
    func_ov002_021d46ac(0x3f, ((id & 0x3ff) << 6) | ((player & 1) | 0x16), (side & 1) | 0x1a | (enabled << 6), 0);
    func_ov002_02244efc(0x24, 0);
}








