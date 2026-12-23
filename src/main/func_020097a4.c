extern unsigned int data_021059b8[];

int func_020097a4(int n)
{
    return data_021059b8[n / 32] & (1 << (n % 32));
}
