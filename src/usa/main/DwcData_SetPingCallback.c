/* DwcData_SetPingCallback: null-checked write to `gDwcDataWork.p->f_60c`,
 * return 1 on success, 0 if pointer is null.
 *
 * mwcc collapses the if/else into ARM's predicated execution
 * (no branch).
 */

typedef struct {
    char _pad_0[0x60c];
    int  f_60c;
} state_60c_t;

extern state_60c_t *gDwcDataWork;

int DwcData_SetPingCallback(int v) {
    state_60c_t *p = gDwcDataWork;
    if (p == 0) return 0;
    p->f_60c = v;
    return 1;
}
