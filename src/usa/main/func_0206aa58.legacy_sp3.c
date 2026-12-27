/* func_0206aa58 -> route as func_0206aa58.legacy_sp3.c (mwcc 1.2/sp4).
 * Free-list drain: if the list (p->f8) is null, return; else for each of
 * DArray_GetCount(list) entries, fetch entry i via DArray_GetItem and release
 * its first word through func_0206b408; then free the list and clear p->f8.
 * VERIFIED byte-exact under sp3, incl. early-return addeq/popeq and the
 * count reloaded each iteration. */
extern int  DArray_GetCount(void *array);
extern int *DArray_GetItem(void *array, int index);
extern void func_0206b408(void *self, int v);
extern void DArray_FreeArray(void *list);

struct S { int f0; char p4[4]; void *f8; };

void func_0206aa58(struct S *p) {
    int i;
    if (p->f8 == 0) return;
    for (i = 0; i < DArray_GetCount(p->f8); i++) {
        int *e = DArray_GetItem(p->f8, i);
        func_0206b408(p, e[0]);
    }
    DArray_FreeArray(p->f8);
    p->f8 = 0;
}
