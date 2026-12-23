/* FSi_WriteMemCallback: StyleA -> helper(a1, a0->f40 + a2, a3); return 0. */
extern void func_02094688(int a, int b, int c);
int FSi_WriteMemCallback(int *a0, int a1, int a2, int a3) {
    func_02094688(a1, a0[10] + a2, a3);
    return 0;
}
