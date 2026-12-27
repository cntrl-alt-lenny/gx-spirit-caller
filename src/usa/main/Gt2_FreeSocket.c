/* Gt2_FreeSocket: teardown.
 *   if self->f1c != 0 { self->f14 = 1; return; }
 *   Gs_CloseSocket(self->f0);
 *   GsHash_FreeTable(self->f0c);
 *   DArray_FreeArray(self->f10);
 *   GsMem_Free(self);
 *   func_020552a8();
 */

typedef struct Obj Obj;
struct Obj {
    int  f0;              /* 0x00 */
    char _4[0x0c - 0x04];
    void *f0c;             /* 0x0c */
    void *f10;             /* 0x10 */
    int  f14;             /* 0x14 */
    char _18[0x1c - 0x18];
    int  f1c;             /* 0x1c */
};

extern int Gs_CloseSocket(int socket);
extern void GsHash_FreeTable(void *self);
extern void DArray_FreeArray(void *v);
extern void GsMem_Free(void *block);
extern void func_020552a8(void);

void Gt2_FreeSocket(Obj *self) {
    if (self->f1c != 0) {
        self->f14 = 1;
        return;
    }
    Gs_CloseSocket(self->f0);
    GsHash_FreeTable(self->f0c);
    DArray_FreeArray(self->f10);
    GsMem_Free(self);
    func_020552a8();
}
