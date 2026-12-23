typedef struct {
    unsigned int id : 13;
    unsigned int flag : 1;
    unsigned int pad : 8;
    unsigned int kind : 8;
    unsigned int top : 2;
} Card;
typedef struct { unsigned int count; char pad[0x864]; } CountRow;
extern CountRow data_ov002_022cf09c[];
extern char data_ov002_022cf08c[];
extern unsigned int func_0202b83c(int id);
extern int func_0202b8fc(int unused0);
extern int func_0202e1e0(int x);
extern int func_ov002_021ca360(int arg0, int arg1);
extern int func_ov002_021b3ef8(int arg0, int arg1, int arg2, int arg3);
extern void func_ov002_02253370(int player, int kind, int idx);
void func_ov002_02249730(int player, int card) {
    unsigned int i = 0;
    int id;
    Card *p;
    char *base;
    if (data_ov002_022cf09c[player & 1].count > i) {
        base = data_ov002_022cf08c + 0x868 * (player & 1);
        p = (Card *)(base + 0x260);
        do {
            id = p->id;
            if (func_0202e1e0(id) != 0 &&
                func_0202b8fc(id) <= 0x5dc &&
                func_0202b83c(id) == func_0202b83c(card) &&
                func_ov002_021ca360(player, id) != 0 &&
                func_ov002_021b3ef8(player, 11, 0x12a1, p->kind * 2 + p->flag) == 0) {
                func_ov002_02253370(player, 13, i);
            }
            i++;
            p++;
        } while (i < *(unsigned int *)(base + 0x10));
    }
}

