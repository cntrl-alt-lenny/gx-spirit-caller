extern void func_ov004_021e791c(int *a, int *b);
extern void func_ov004_021f975c(int a);
extern void func_ov004_021f91bc(int a);

void func_ov004_021e3ac0(int a)
{
    int v;

    func_ov004_021e791c(&v, 0);
    if (v == 1) {
        func_ov004_021f975c(a);
    } else if (v == 2) {
        func_ov004_021f91bc(a);
    }
}
