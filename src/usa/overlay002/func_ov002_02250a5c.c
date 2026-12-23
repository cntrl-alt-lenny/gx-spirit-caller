extern char data_ov002_022cf08c[];
extern unsigned int data_ov002_022cf098[];
extern unsigned int data_ov002_022cf09c[];
extern unsigned int data_ov002_022cf0a0[];
extern int func_0202df24(int, int);
extern int func_ov002_021bad9c(int, int, int);
extern int func_ov002_021baf88(int);
extern int func_ov002_021c3304(int, int, int);
extern int func_ov002_021ca360(int, int);
extern void func_ov002_02253370(int, int, int);
struct Entry { unsigned int id:13; unsigned int rest:19; };
void func_ov002_02250a5c(int player, int unused, int card) {
    int off = (player & 1) * 0x868;
    unsigned int i = 0;
    if (*(unsigned int *)((char *)data_ov002_022cf09c + off) > i) {
        struct Entry *e = (struct Entry *)(data_ov002_022cf08c + off + 0x260);
        char *base = data_ov002_022cf08c + off;
        do {
            if (func_0202df24(e->id, card) != 0 && func_ov002_021ca360(player, card) != 0)
                func_ov002_02253370(player, 13, i);
            i++;
            e++;
        } while (i < *(unsigned int *)(base + 0x10));
    }
    if (func_ov002_021baf88(0x159d) == 0 || func_ov002_021bad9c(player, 0x158b, -1) != 0) {
        i = 0;
        if (*(unsigned int *)((char *)data_ov002_022cf0a0 + off) > i) {
            struct Entry *e = (struct Entry *)(data_ov002_022cf08c + off + 0x418);
            char *base = data_ov002_022cf08c + off;
            do {
                if (func_0202df24(e->id, card) != 0 && func_ov002_021c3304(player, player, i) != 0)
                    func_ov002_02253370(player, 14, i);
                i++;
                e++;
            } while (i < *(unsigned int *)(base + 0x14));
        }
    }
    i = 0;
    if (*(unsigned int *)((char *)data_ov002_022cf098 + off) > i) {
        struct Entry *e = (struct Entry *)(data_ov002_022cf08c + off + 0x120);
        char *base = data_ov002_022cf08c + off;
        do {
            if (func_0202df24(e->id, card) != 0 && func_ov002_021ca360(player, card) != 0)
                func_ov002_02253370(player, 11, i);
            i++;
            e++;
        } while (i < *(unsigned int *)(base + 0xc));
    }
}


