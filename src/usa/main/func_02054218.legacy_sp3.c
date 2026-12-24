/* func_02054218: r = DArray_GetItem(a0, a2); memcpy(r, a1, a0->f8). legacy_sp3 tier
 * (1.2/sp4). */
extern int DArray_GetItem(int *, int);
extern void *memcpy(int, int, int);
void func_02054218(int *a0, int a1, int a2){
    int r = DArray_GetItem(a0, a2);
    memcpy(r, a1, a0[2]);
}
