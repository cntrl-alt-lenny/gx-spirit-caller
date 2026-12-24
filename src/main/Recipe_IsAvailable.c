extern unsigned int data_02105bb0[][2];
extern void func_02008c10(void);

int Recipe_IsAvailable(int rec, int n)
{
    func_02008c10();
    return (data_02105bb0[rec][n / 32] >> (n % 32)) & 1;
}
