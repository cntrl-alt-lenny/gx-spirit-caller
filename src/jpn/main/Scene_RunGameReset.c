/* Scene_RunGameReset: call Scene_Reset, return 1.
 *
 *     stmdb sp!, {r3, lr}
 *     bl Scene_Reset
 *     mov r0, #1
 *     ldmia sp!, {r3, pc}
 */

extern void Scene_Reset(void);

int Scene_RunGameReset(void) {
    Scene_Reset();
    return 1;
}
