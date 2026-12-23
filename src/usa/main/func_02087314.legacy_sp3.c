extern int data_021a4778;
extern void func_02094e80(int a, int b);

int func_02087314(int mask)
{
    if (mask == 0) {
        return 1;
    }
    if (mask & data_021a4778) {
        return 0;
    }
    func_02094e80(mask, 0);
    data_021a4778 |= mask;
    return 1;
}
