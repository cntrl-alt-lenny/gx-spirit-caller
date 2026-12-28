/* DwcData_SetSendCallback: same shape as DwcData_SetPingCallback on f_600.
 *
 *     ldr r1, .L_02052814
 *     ldr r1, [r1, #0x0]
 *     cmp r1, #0x0
 *     moveq r0, #0x0
 *     strne r0, [r1, #0x600]
 *     movne r0, #0x1
 *     bx  lr
 */

typedef struct {
    char _pad_0[0x600];
    int  f_600;
} state_600_t;

extern state_600_t *gDwcDataWork;

int DwcData_SetSendCallback(int v) {
    state_600_t *p = gDwcDataWork;
    if (p == 0) return 0;
    p->f_600 = v;
    return 1;
}
