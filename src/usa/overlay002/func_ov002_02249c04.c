typedef struct { unsigned int id : 13; unsigned int rest : 19; } Card;
extern char data_ov002_022cf08c[];
extern unsigned int data_ov002_022cf0a0[];
extern int func_0202e1e0(int x);
extern int func_0202b8fc(int unused0);
extern int func_0202e21c(int unused0);
extern void func_ov002_02253370(int player, int kind, int idx);
void func_ov002_02249c04(int player) {
    unsigned int i = 0;
    int off = (player & 1) * 0x868;
    int id;
    Card *p;
    char *row;
    if (*(unsigned int *)((char *)data_ov002_022cf0a0 + off) > i) {
        row = data_ov002_022cf08c + off;
        p = (Card *)(row + 0x418);
        do {
            id = p->id;
            if (func_0202e1e0(id) != 0 && func_0202b8fc(id) <= 0x5dc && func_0202e21c(id) == 0) {
                func_ov002_02253370(player, 14, i);
            }
            i++;
            p++;
        } while (i < *(unsigned int *)(row + 0x14));
    }
}
