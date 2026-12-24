/* NNS_GfdInitFrmPlttVramManager: store arg into allocator base, reset, then on a flag
 * install two function-pointer slots.
 *
 *   stmdb sp!, {r4, lr}
 *   ldr  r2, =data_021a0804
 *   mov  r4, r1               ; cache flag
 *   str  r0, [r2, #0x8]       ; g.base = size
 *   bl   NNS_GfdResetFrmPlttVramState        ; reset allocator
 *   cmp  r4, #0x0
 *   ldmeqia sp!, {r4, pc}     ; flag==0 -> return
 *   ldr  r3, =NNS_GfdAllocFrmPlttVram
 *   ldr  r1, =data_0210201c
 *   ldr  r2, =NNS_GfdFreeFrmPlttVram
 *   ldr  r0, =data_02102020
 *   str  r3, [r1]             ; data_0210201c = NNS_GfdAllocFrmPlttVram
 *   str  r2, [r0]             ; data_02102020 = NNS_GfdFreeFrmPlttVram
 *   ldmia sp!, {r4, pc}
 *
 * data_0210201c / data_02102020 are void* slots (see their data .c).
 */

typedef struct {
    int cur;   /* +0x0 */
    int end;   /* +0x4 */
    int base;  /* +0x8 */
} Heap0207e370;

extern Heap0207e370 data_021a0804;
extern void *data_0210201c;
extern void *data_02102020;
extern void  NNS_GfdResetFrmPlttVramState(void);
extern int   NNS_GfdAllocFrmPlttVram(unsigned int size, int flag, int direction);
extern int   NNS_GfdFreeFrmPlttVram(void);

void NNS_GfdInitFrmPlttVramManager(int size, int flag) {
    data_021a0804.base = size;
    NNS_GfdResetFrmPlttVramState();
    if (flag != 0) {
        data_0210201c = (void *)NNS_GfdAllocFrmPlttVram;
        data_02102020 = (void *)NNS_GfdFreeFrmPlttVram;
    }
}
