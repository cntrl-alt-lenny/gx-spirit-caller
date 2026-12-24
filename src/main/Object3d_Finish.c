/* Object3d_Finish: if gObject3dState[0x14] is non-null, dispatch it via
 * Task_InvokeLocked and then clear the slot.
 *
 *     stmdb sp!, {r3, lr}
 *     ldr   r0, .L_0200adb8
 *     ldr   r0, [r0, #0x14]
 *     cmp   r0, #0x0
 *     ldmeqia sp!, {r3, pc}            ; null → return
 *     bl    Task_InvokeLocked
 *     ldr   r0, .L_0200adb8
 *     mov   r1, #0x0
 *     str   r1, [r0, #0x14]            ; slot = NULL
 *     ldmia sp!, {r3, pc}
 *   .L_0200adb8: .word gObject3dState
 */

extern void Task_InvokeLocked(void *p);

typedef struct {
    char  _pad_00[0x14];
    void *slot;
} data_02186ae8_t;

extern data_02186ae8_t gObject3dState;

void Object3d_Finish(void) {
    void *p = gObject3dState.slot;
    if (p == 0) return;
    Task_InvokeLocked(p);
    gObject3dState.slot = 0;
}
