extern char data_ov002_022cf08c[];
extern int data_ov002_022cf09c[];
extern int data_ov002_022cf0a0[];
extern void Ov002_SwapCardWords(int *a, int *b);

void func_ov002_021c30f4(int player) {
    int i;
    int offs = (player & 1) * 0x868;
    int a = *(int *)((char *)data_ov002_022cf09c + offs);
    int b = *(int *)((char *)data_ov002_022cf0a0 + offs);
    i = (a > b ? a : b) - 1;
    if (i >= 0) {
        char *base = data_ov002_022cf08c + offs;
        int *p = (int *)(base + 0x418) + i;
        int *q = (int *)(base + 0x260) + i;
        do {
            Ov002_SwapCardWords(q, p);
            p--;
            q--;
        } while (--i >= 0);
    }
    *(int *)((char *)data_ov002_022cf09c + offs) = b;
    *(int *)((char *)data_ov002_022cf0a0 + offs) = a;
}
