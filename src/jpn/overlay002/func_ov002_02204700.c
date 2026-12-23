extern char data_ov002_022cf08c[];
extern unsigned int func_ov002_021bbdcc(int player);

int func_ov002_02204700(void)
{
    int i;

    for (i = 0; i < 2; i++) {
        unsigned int n = func_ov002_021bbdcc(i);
        unsigned int v = *(unsigned int *)(data_ov002_022cf08c + (i & 1) * 0x868 + 0xc);
        v += n;
        if (v >= 6) {
            return 1;
        }
    }
    return 0;
}
