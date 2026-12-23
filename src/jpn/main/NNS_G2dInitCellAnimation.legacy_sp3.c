extern void func_0207f7e0(int *p, int x);
extern void func_0207e7d0(int *self);
extern int func_0207fc60(int *a, void *b);

void NNS_G2dInitCellAnimation(int *a, void *b, int c)
{
    a[12] = c;
    a[13] = -1;
    func_0207f7e0(a + 14, 1);
    func_0207e7d0(a);
    func_0207fc60(a, b);
}
