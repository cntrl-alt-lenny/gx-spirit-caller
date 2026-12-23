extern unsigned int data_021a1858[];

void func_02082184(unsigned int a, int x, int y, int z)
{
    data_021a1858[a] = ((x >> 3) & 0x3ff) | (((y >> 3) & 0x3ff) << 10) | (((z >> 3) & 0x3ff) << 20) | (a << 30);
}
