extern int func_ov002_021baf88(int);
extern void func_ov002_021e280c(int arg0);
extern unsigned char data_ov002_022d008c[];

int func_ov002_02256020(void)
{
    int active = func_ov002_021baf88(0x1510) > 0;
    if (active == ((*(unsigned int *)(data_ov002_022d008c + 0xd0) >> 2) & 1)) {
        return 0;
    }
    func_ov002_021e280c(active);
    return 1;
}
