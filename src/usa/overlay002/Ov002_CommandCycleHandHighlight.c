extern char data_ov002_022ce870[];
extern char data_ov002_022cf098[];
extern long long _u32_div_f(unsigned int, unsigned int);
extern int func_ov002_0229acd0(int cmd, int a, int b, int c);

void Ov002_CommandCycleHandHighlight(void)
{
    int side = (*(unsigned short *)data_ov002_022ce870 & 0x8000) ? 1 : 0;
    unsigned int cnt = *(unsigned int *)(data_ov002_022cf098 + (side & 1) * 0x868);
    if (cnt < 2) {
        *(int *)(data_ov002_022ce870 + 0x80c) = 0;
        return;
    }
    {
        unsigned int t = *(unsigned int *)(data_ov002_022ce870 + 0x810);
        if (t > 0x20) {
            *(int *)(data_ov002_022ce870 + 0x80c) = 0;
            return;
        }
        *(unsigned int *)(data_ov002_022ce870 + 0x810) = t + 1;
        {
            long long r = _u32_div_f(t >> 1, cnt);
            func_ov002_0229acd0(7, side, 0xb, (int)(r >> 32));
        }
    }
}
