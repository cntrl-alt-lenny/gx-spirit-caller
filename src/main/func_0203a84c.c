/* func_0203a84c - bit-flag fast path via func_02089024, else iterate list until f14==a0 */

extern void *func_02089024(int a0);
extern void *func_0207cfdc(void *list, void *prev);
extern int   data_0219c494;

void *func_0203a84c(int a0)
{
    void *e;
    void *list;

    if (!(a0 & 0x8000000)) {
        void *r = func_02089024(a0);
        if (r)
            return (char *)r - 0x20;
    }

    list = &data_0219c494;
    e = 0;
    while ((e = func_0207cfdc(list, e)) != 0 &&
           *(int *)((char *)e + 0x14) != a0)
        ;
    return e;
}
