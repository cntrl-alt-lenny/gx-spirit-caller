typedef unsigned short u16;
extern char data_ov002_022cf0c4[];
extern void Ov002_ComputeCardStats(int a, int b, int *out);
void func_ov002_0227adf0(int a, int b, int *out)
{
    if (*(u16 *)(data_ov002_022cf0c4 + (a & 1) * 0x868 + b * 0x14) == 0) {
        *(u16 *)(data_ov002_022cf0c4 + (a & 1) * 0x868 + b * 0x14) = 1;
        Ov002_ComputeCardStats(a, b, out);
        *(u16 *)(data_ov002_022cf0c4 + (a & 1) * 0x868 + b * 0x14) = 0;
    } else {
        Ov002_ComputeCardStats(a, b, out);
    }
}
