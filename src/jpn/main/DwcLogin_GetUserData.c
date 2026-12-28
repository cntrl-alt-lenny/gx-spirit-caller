/* DwcLogin_GetUserData: returns `data->p ? data->p->f_1c : 0`.
 * Same shape as Dwc_GetSessionState on a different data global, different offset.
 */

typedef struct {
    char _pad[0x1c];
    void *f_1c;
} state_0219dc78_inner_t;

extern state_0219dc78_inner_t *gDwcLogin;

void *DwcLogin_GetUserData(void) {
    return gDwcLogin ? gDwcLogin->f_1c : 0;
}
