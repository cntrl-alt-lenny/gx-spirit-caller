/* DwcData_SetReceiveCallback: same shape as DwcData_SetPingCallback on f_604. */

typedef struct {
    char _pad_0[0x604];
    int  f_604;
} state_604_t;

extern state_604_t *gDwcDataWork;

int DwcData_SetReceiveCallback(int v) {
    state_604_t *p = gDwcDataWork;
    if (p == 0) return 0;
    p->f_604 = v;
    return 1;
}
