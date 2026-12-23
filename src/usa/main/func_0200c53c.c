/* func_0200c53c: conditional Task_InvokeLocked + clear flag.
 * If p->f_274 non-null, invoke it and zero the slot. Always:
 * f_278=0, clear bit 0x10000000 in f_7c. Returns 1.
 */

extern void Task_InvokeLocked(void *p);

typedef struct {
    char         _pad7c[0x7c];
    unsigned int f_7c;
    char         _pad274[0x274 - 0x80];
    void        *f_274;
    int          f_278;
} state_0200c558_t;

int func_0200c53c(state_0200c558_t *p) {
    if (p->f_274) {
        Task_InvokeLocked(p->f_274);
        p->f_274 = 0;
    }
    p->f_278 = 0;
    p->f_7c &= ~0x10000000u;
    return 1;
}
