extern unsigned int data_021058d8[];

int PlayerTitle_IsUnlocked(int n)
{
    return data_021058d8[n / 32] & (1 << (n % 32));
}
