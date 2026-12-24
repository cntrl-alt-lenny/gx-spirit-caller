extern char data_ov002_022cf08c[];
extern char data_ov002_022cf09c[];
extern void Ov002_SwapCardWords(int *a, int *b);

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
            Ov002_SwapCardWords(p, base + (n - 1 - i));
            i++;
            p++;
        } while (i < half);
    }
}
