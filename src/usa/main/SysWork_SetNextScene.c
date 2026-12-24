/* SysWork_SetNextScene: hard-tier setter — write-side counterpart of the
 * SysWork_GetNextScene getter (both touch offset 0x814 in the state
 * singleton returned by GetSystemWork).
 *
 *     stmdb sp!, {r4, lr}
 *     mov   r4, r0                  ; cache incoming value
 *     bl    GetSystemWork           ; r0 = state ptr
 *     str   r4, [r0, #0x814]        ; state[0x814] = value
 *     ldmia sp!, {r4, pc}
 *
 * 5 ARM instructions, 0x14 bytes. The cache-into-r4 pattern is forced
 * by the `bl` clobbering r0; mwcc picks the lowest callee-saved slot
 * for the value argument.
 */

extern char *GetSystemWork(void);

void SysWork_SetNextScene(int value) {
    *(int *)(GetSystemWork() + 0x814) = value;
}
