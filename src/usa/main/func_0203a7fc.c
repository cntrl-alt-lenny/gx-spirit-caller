/* func_0203a7fc - bit-flag fast path via func_02088f3c, else iterate list until f14==a0 */

extern void *func_02088f3c(int a0);
extern void *func_0207cef4(void *list, void *prev);
extern int   data_0219c3b4;

void *func_0203a7fc(int a0)
{
    void *e;
    void *list;

    if (!(a0 & 0x8000000)) {
        void *r = func_02088f3c(a0);
        if (r)
            return (char *)r - 0x20;
    }

    list = &data_0219c3b4;
    e = 0;
    while ((e = func_0207cef4(list, e)) != 0 &&
           *(int *)((char *)e + 0x14) != a0)
        ;
    return e;
}
