/* Duelist_SetMet (main, class D) — 16-bit field insert into entry->fc, store-order.
 * a0=r0(->r6), v=r1(->r4). w=GetSystemWork()(->r5). idx=Duelist_GetPerson(a0).
 * e = w + (idx-1)*0x18. f = *(int*)(e+0xc);
 * *(int*)(e+0xc) = (f & 0xFFFF0000) | (v & 0xFFFF).
 * asm builds (v<<16)>>16 (lsl#16;lsr#16) for the low-16 truncate and ANDs f with
 * rsb(0x10000)= 0xFFFF0000; orr operand order = (high-preserved) | (v low16). */
extern char *GetSystemWork(void);
extern int Duelist_GetPerson(int);

void Duelist_SetMet(int a0, int v) {
    char *w = GetSystemWork();
    int idx = Duelist_GetPerson(a0);
    int *p = (int *)(w + (idx - 1) * 24 + 0xc);
    *p = (*p & 0xFFFF0000) | ((unsigned)(v << 16) >> 16);
}
