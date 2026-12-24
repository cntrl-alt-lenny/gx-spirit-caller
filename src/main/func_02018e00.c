/* func_02018e00 (main, class D) — bitfield insert bit0 into entry->f10, store-order.
 * a0=r0(->r6), b=r1(->r5). w=GetSystemWork()(->r4). idx=Duelist_GetPerson(a0).
 * e = w + (idx-1)*0x18 (mla r2,(idx-1),#0x18,r4). f = *(int*)(e+0x10);
 * *(int*)(e+0x10) = (f & ~1) | (b & 1). orr operand-order is (cleared)|(b&1) -> bic result first.
 * Stride 0x18 written as *24 decimal per the matched func_02018d98 family. */
extern char *GetSystemWork(void);
extern int Duelist_GetPerson(int);

void func_02018e00(int a0, int b) {
    char *w = GetSystemWork();
    int idx = Duelist_GetPerson(a0);
    int *p = (int *)(w + (idx - 1) * 24 + 0x10);
    *p = (*p & ~1) | (b & 1);
}
