extern unsigned int data_02105ad0[][2];
extern void func_02008bf4(void);

int Recipe_IsAvailable(int rec, int n)
{
    func_02008bf4();
    return (data_02105ad0[rec][n / 32] >> (n % 32)) & 1;
}
