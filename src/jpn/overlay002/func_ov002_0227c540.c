extern int func_ov002_021baf88(int a);
extern char data_ov002_022cf08c[];

int func_ov002_0227c540(int a)
{
    int v = func_ov002_021baf88(0x132c) * 500;
    int x = *(int *)(data_ov002_022cf08c + (a & 1) * 0x868);
    return x > v;
}
