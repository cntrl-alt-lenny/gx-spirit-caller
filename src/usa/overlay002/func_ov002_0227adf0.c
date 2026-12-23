typedef unsigned short u16;
extern char data_ov002_022cf0c4[];
extern void func_ov002_021c4bbc(int a, int b, int *out);
void func_ov002_0227adf0(int a, int b, int *out)
{
    if (*(u16 *)(data_ov002_022cf0c4 + (a & 1) * 0x868 + b * 0x14) == 0) {
        *(u16 *)(data_ov002_022cf0c4 + (a & 1) * 0x868 + b * 0x14) = 1;
        func_ov002_021c4bbc(a, b, out);
        *(u16 *)(data_ov002_022cf0c4 + (a & 1) * 0x868 + b * 0x14) = 0;
    } else {
        func_ov002_021c4bbc(a, b, out);
    }
}
