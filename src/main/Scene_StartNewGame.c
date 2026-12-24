/* Scene_StartNewGame: set field, set flag, call, restore field.
 *
 *     push  {r3, lr}
 *     ldr   r0, .L_02000ef4       ; r0 = &gSharedState
 *     mov   r1, #0x6
 *     str   r1, [r0, #0xb64]      ; .f_b64 = 6
 *     mov   r1, #0x1
 *     str   r1, [r0, #0x3c]       ; .f_3c = 1
 *     bl    Scene_Push
 *     ldr   r0, .L_02000ef4
 *     mov   r1, #0x3
 *     str   r1, [r0, #0xb64]      ; .f_b64 = 3
 *     pop   {r3, pc}
 */

typedef struct {
    char _pad0[0x3c];
    int  f_3c;
    char _pad1[0xb24];
    int  f_b64;
} state_021040ac_t;

extern state_021040ac_t gSharedState;
extern void Scene_Push(void);

void Scene_StartNewGame(void) {
    gSharedState.f_b64 = 6;
    gSharedState.f_3c = 1;
    Scene_Push();
    gSharedState.f_b64 = 3;
}
