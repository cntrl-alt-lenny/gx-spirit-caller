/* func_02054314: load callback at +0x10, null-check, else call it with
 * the result of DArray_GetItem(p, idx). Callback is RELOADED after the
 * call (read p->cb twice, do not bind to a local). */

extern void *DArray_GetItem(void *array, int index);

typedef struct {
    char  _pad00[0x10];
    void (*cb)(void *);   /* +0x10 */
} Obj02054314;

void func_02054314(Obj02054314 *p, int idx) {
    if (p->cb != 0)
        p->cb(DArray_GetItem(p, idx));
}
