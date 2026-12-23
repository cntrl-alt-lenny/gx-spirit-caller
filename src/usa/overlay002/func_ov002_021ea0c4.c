typedef struct {
    unsigned short id;
    unsigned short side:1;
    unsigned short kind:5;
    unsigned short rest:10;
    unsigned short pad4:6;
    unsigned short value:9;
    unsigned short rest4:1;
} Card;
struct Row {
    unsigned int id:13;
    unsigned int side:1;
    unsigned int pad:8;
    unsigned int value:8;
    unsigned int rest:2;
    char padding[16];
};
struct Table { char header[0x30]; struct Row rows[100]; char tail[104]; };
extern char data_ov002_022cf08c[];
extern char data_ov002_022cf0c4[];
extern int func_ov002_021b8eec(int a0, int a1);
extern int func_ov002_021c1e10(Card *card, int side, int slot);
extern int func_ov002_021c1fa4(Card *card, int side, int slot, int check);
int func_ov002_021ea0c4(Card *card, int side, int slot) {
    int off, pos;
    char *base;
    if (slot < 5) {
        if (func_ov002_021b8eec(side, slot) == 0) return 0;
    }
    pos = slot * 20;
    off = (side & 1) * 0x868;
    if (((struct Row *)(data_ov002_022cf08c + off + 0x30))[slot].id == 0) return 0;
    if (*(unsigned short *)(data_ov002_022cf0c4 + off + pos) == 0) return 0;
    if (func_ov002_021c1e10(card, side, slot) == 0) return 0;
    if ((((struct Row *)(data_ov002_022cf08c + off + 0x30))[slot].value * 2 + ((struct Row *)(data_ov002_022cf08c + off + 0x30))[slot].side) == card->value) return 0;
    return func_ov002_021c1fa4(card, side, slot, 0) != 0;
}








