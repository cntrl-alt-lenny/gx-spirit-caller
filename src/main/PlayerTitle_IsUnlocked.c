extern unsigned int data_021059b8[];

int PlayerTitle_IsUnlocked(int n)
{
    return data_021059b8[n / 32] & (1 << (n % 32));
}
