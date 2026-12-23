typedef unsigned int u32;

extern u32 data_027e0000[];
extern void func_ov004_02200b7c(int);

void func_ov004_0220010c(void)
{
    func_ov004_02200b7c(1);
    *(u32 *)((char *)data_027e0000 + 0x3ff8) |= 1;
}
