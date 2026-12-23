/* func_0209d630: IRQ-bracketed null-checked halfword load — return
 * `data->p ? data->p->h_150 : 0` (offset = 0x100 + 0x50 = 0x150).
 */

extern int  OS_DisableIrq(void);
extern void OS_RestoreIrq(int mask);

typedef struct {
    char           _pad[0x150];
    unsigned short h_150;
} state_021a8d2c_h150_t;

extern state_021a8d2c_h150_t *data_021a8c4c;

int func_0209d630(void) {
    int saved = OS_DisableIrq();
    state_021a8d2c_h150_t *p = data_021a8c4c;
    int v = p ? p->h_150 : 0;
    OS_RestoreIrq(saved);
    return v;
}
