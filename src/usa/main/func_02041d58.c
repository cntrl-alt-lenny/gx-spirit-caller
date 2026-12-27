/* func_02041d58: thunk — pass `*(int *)(p + 0x1124)` to CPS_Resolve.
 *
 *     ldr ip, =CPS_Resolve
 *     add r0, r0, #0x1000
 *     ldr r0, [r0, #0x124]    ; offset 0x1124 split: 0x1000 + 0x124
 *     bx ip
 */

extern int CPS_Resolve(int str);

int func_02041d58(void *p) {
    return CPS_Resolve(*(int *)((char *)p + 0x1124));
}
