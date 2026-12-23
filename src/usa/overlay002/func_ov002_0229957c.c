extern int data_ov002_022cd444[];
extern char data_ov002_022d008c[];
extern char data_ov002_022cf1a8[];
extern int func_ov002_0227c540(int a);
extern int func_ov002_021c9d34(int a);
extern int func_ov002_021c9bb4(int arg0);
extern int func_ov002_022863c0(int a, int *out);
extern int func_ov002_02298cbc(int a, int b, int c);

int func_ov002_0229957c(void)
{
    int a = *(int *)(data_ov002_022d008c + 0xcec);
    int out;
    int b;
    switch (data_ov002_022cd444[2]) {
    case 0:
        if (!func_ov002_0227c540(a) ||
            ((*(unsigned int *)(data_ov002_022cf1a8 + (a & 1) * 0x868) >> 17) & 1) ||
            (!func_ov002_021c9d34(a) && !func_ov002_021c9bb4(a))) {
            data_ov002_022cd444[2]++;
            return 0;
        }
        b = func_ov002_022863c0(a, &out);
        if (b > -1) {
            if (func_ov002_02298cbc(a, b, out)) {
                data_ov002_022cd444[2]++;
            }
            return 0;
        }
        data_ov002_022cd444[2]++;
        return 0;
    default:
        return 1;
    }
}
