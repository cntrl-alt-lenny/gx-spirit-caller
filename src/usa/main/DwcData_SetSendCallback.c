/* DwcData_SetSendCallback: same shape as DwcData_SetPingCallback on f_600. */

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
