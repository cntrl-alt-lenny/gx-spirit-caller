/* func_0205cab4: teardown via arg1 (=p). arg0 unused.
 *   func_02054e54(p->+8, 2); Gs_CloseSocket(p->+8)
 *   free(p->+0x18); p->+0x18=0; free(p->+0x28); p->+0x28=0
 *   if (p->+0x38) { DArray_FreeArray(p->+0x38); p->+0x38=0; }
 *   free(p)
 */

extern void GsMem_Free(void *block);
extern void DArray_FreeArray(void *p);
extern int func_02054e54(void *p, int v);
extern int Gs_CloseSocket(void *socket);

typedef struct {
    char  _pad_00[0x8];
    void *f8;     /* +0x08 */
    char  _pad_0c[0x18 - 0xc];
    void *f18;    /* +0x18 */
    char  _pad_1c[0x28 - 0x1c];
    void *f28;    /* +0x28 */
    char  _pad_2c[0x38 - 0x2c];
    void *f38;    /* +0x38 */
} Teardown;

void func_0205cab4(void *unused, Teardown *p) {
    func_02054e54(p->f8, 2);
    Gs_CloseSocket(p->f8);
    GsMem_Free(p->f18); p->f18 = 0;
    GsMem_Free(p->f28); p->f28 = 0;
    if (p->f38 != 0) {
        DArray_FreeArray(p->f38);
        p->f38 = 0;
    }
    GsMem_Free(p);
}
