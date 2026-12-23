/* FSi_ReadMemCallback: StyleA -> helper(a0->f40 + a2, a1, a3); return 0. */
extern void func_02094688(int a, int b, int c);
int FSi_ReadMemCallback(int *a0, int a1, int a2, int a3) {
    func_02094688(a0[10] + a2, a1, a3);
    return 0;
}
