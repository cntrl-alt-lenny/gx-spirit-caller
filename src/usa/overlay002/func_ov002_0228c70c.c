extern int data_ov002_022cd444;
extern unsigned int func_ov002_022575f0(int a);
extern int func_ov002_0228c474(int a, unsigned int b, int c, int d);

int func_ov002_0228c70c(int a, int b, int c, int d, int e)
{
    unsigned int v = func_ov002_022575f0(a);
    unsigned int bit = 1;
    v &= ~(bit << (e + (b << 4)));
    data_ov002_022cd444 = b;
    return func_ov002_0228c474(b, v, c, d);
}
