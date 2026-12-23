/* func_02062888: tail-call w/ 3 field-deref args. Calls
 * func_0206283c(p->f_8, p->f_0, p->h_4).
 */

extern int func_0206283c(void *self, int b, unsigned short c);

typedef struct {
    int            f_0;
    unsigned short h_4;
    char           _pad6[0x2];
    void          *f_8;
} state_020628fc_t;

int func_02062888(state_020628fc_t *p) {
    return func_0206283c(p->f_8, p->f_0, p->h_4);
}
