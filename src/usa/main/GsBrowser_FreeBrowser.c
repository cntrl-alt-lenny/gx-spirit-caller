/* push {r4, lr}; mov r4, r0
 *   add r0, r4, #76; bl func_0206a9bc   ; (&self + 76)
 *   mov r0, r4; bl func_02068058        ; (self)
 *   mov r0, r4; bl GsMem_Free        ; (self)
 *   pop
 */

struct F02068f54 {
    char pad[76];
    char sub[1];  /* substruct at offset 76 */
};

extern void func_0206a9bc(void *p);
extern void func_02068058(struct F02068f54 *self);
extern void GsMem_Free(struct F02068f54 *block);

void GsBrowser_FreeBrowser(struct F02068f54 *self) {
    func_0206a9bc(self->sub);
    func_02068058(self);
    GsMem_Free(self);
}
