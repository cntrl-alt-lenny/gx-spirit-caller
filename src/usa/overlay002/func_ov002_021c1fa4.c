typedef struct {
    unsigned short id;
    unsigned short side:1;
    unsigned short kind:5;
    unsigned short rest:10;
} Card;
extern char data_ov002_022cf0c4[];
extern char data_ov002_022cf0cc[];
extern int func_0202e1e0(int x);
extern int func_0202ed3c(int a0);
extern int func_ov002_021b306c(int arg0, int arg1, int arg2);
extern int func_ov002_021b3538(int player, int idx);
extern int func_ov002_021b3dec(int arg0, int arg1, int arg2);
extern int func_ov002_021b58d0(Card *card);
extern int func_ov002_021b8eec(int a0, int a1);
extern int func_ov002_021b9dec(int player, int idx);
extern int func_ov002_021bb4c8(int player, int want);
int func_ov002_021c1fa4(Card *card, int side, int slot, int check)
{
    int id;
    int valid = 1;
    int off, pos;
    int inRange = 0;
    if (card->kind >= 5 && card->kind <= 10) inRange = 1;
    if (inRange == 0) {
        if (func_0202e1e0(card->id) != 0) valid = 0;
    }
    if (card->id == 0) return 1;
    off = (side & 1) * 0x868;
    pos = slot * 0x14;
    if (*(unsigned short *)(data_ov002_022cf0c4 + off + pos) != 0) {
        id = func_ov002_021b9dec(side, slot);
        switch (id) {
        case 0x150c:
            if (!((*(unsigned int *)(data_ov002_022cf0cc + off + pos) >> 6) & 1)) {
                if (slot >= 5) {
                    if (func_ov002_021b3538(side, slot) != 0xffff) return 0;
                }
            }
            break;
        case 0x1645:
            if (!((*(unsigned int *)(data_ov002_022cf0cc + off + pos) >> 6) & 1)) {
                if (slot <= 4 && valid != 0) return 0;
            }
            break;
        }
        if (func_ov002_021b3dec(side, slot, 0x1a5c) != 0) return 0;
        if (check != 0 && slot <= 4) {
            if (func_ov002_021b306c(side, slot, 0x150a) != 0) {
                int flags = func_ov002_021b58d0(card);
                if (func_ov002_021b8eec(side, slot) == 0 || flags == 0 || (flags & 2)) return 0;
            }
        }
        if (func_0202ed3c(id) != 0) {
            if (func_ov002_021bb4c8(side, 0x1a05) != 0) return 0;
        }
    } else {
        if (slot >= 5) {
            if (func_ov002_021b3dec(0, 11, 0x153c) != 0) return 0;
        }
    }
    return 1;
}






