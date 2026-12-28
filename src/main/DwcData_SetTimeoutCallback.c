/* DwcData_SetTimeoutCallback: same shape as DwcData_SetPingCallback on f_608.
 *
 *     ldr r1, .L_020527d4
 *     ldr r1, [r1, #0x0]
 *     cmp r1, #0x0
 *     moveq r0, #0x0
 *     strne r0, [r1, #0x608]
 *     movne r0, #0x1
 *     bx  lr
 */

typedef struct {
    char _pad_0[0x608];
    int  f_608;
} state_608_t;

extern state_608_t *gDwcDataWork;

int DwcData_SetTimeoutCallback(int v) {
    state_608_t *p = gDwcDataWork;
    if (p == 0) return 0;
    p->f_608 = v;
    return 1;
}
