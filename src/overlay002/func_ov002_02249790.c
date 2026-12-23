typedef struct {
    unsigned int id : 13;
    unsigned int rest : 19;
} Card;
extern char data_ov002_022cf16c[];
extern char data_ov002_022cf180[];
extern unsigned int func_0202b878(int id);
extern void func_ov002_02253458(int player, int kind, int idx);

void func_ov002_02249790(int arg0) {
    unsigned int i;
    Card *p;
    char *base;
    int player = 1 - arg0;
    i = 0;
    if (*(unsigned int *)(data_ov002_022cf180 + (player & 1) * 0x868) > i) {
        base = data_ov002_022cf16c + (player & 1) * 0x868;
        p = (Card *)(base + 0x418);
        do {
            if (func_0202b878(p->id) == 0x16) {
                func_ov002_02253458(player, 14, i);
            }
            i++;
            p++;
        } while (i < *(unsigned int *)(base + 0x14));
    }
}
