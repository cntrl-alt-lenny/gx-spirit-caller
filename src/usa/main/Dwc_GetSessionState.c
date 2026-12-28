/* Dwc_GetSessionState: returns `data->p ? data->p->f_24 : 0` (null-checked deref). */

typedef struct {
    char _pad[0x24];
    int  f_24;
} state_0219daec_inner_t;

extern state_0219daec_inner_t *gDwcControl;

int Dwc_GetSessionState(void) {
    return gDwcControl ? gDwcControl->f_24 : 0;
}
