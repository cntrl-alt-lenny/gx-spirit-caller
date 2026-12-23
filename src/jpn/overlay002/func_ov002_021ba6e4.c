extern char data_ov002_022cf08c[];
extern char data_ov002_022cf09c[];
extern void func_ov002_021b90f0(int *a, int *b);

void func_ov002_021ba6e4(int idx)
{
    int off = (idx & 1) * 0x868;
    int i = 0;
    int n = *(int *)(data_ov002_022cf09c + off);
    int half = n / 2;
    int *base;
    int *p;

    if (half > 0) {
        p = (int *)(data_ov002_022cf08c + off + 0x260);
        base = p;
        do {
            func_ov002_021b90f0(p, base + (n - 1 - i));
            i++;
            p++;
        } while (i < half);
    }
}
