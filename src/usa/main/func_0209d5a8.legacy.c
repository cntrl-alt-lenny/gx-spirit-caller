/* The assembly IRQ primitive returns its previous mask in r0. */
extern int OS_DisableIrq(void);
extern void OS_RestoreIrq(int unused0);
extern void func_020927e4(void *address, unsigned int size);

typedef struct {
    char _pad[0x86];
    unsigned short h_86;
} state_inner_t;

typedef struct {
    int f_0;
    state_inner_t *p;
} state_t;

extern state_t *data_021a8c4c;

int func_0209d5a8(void) {
    state_inner_t *p;
    unsigned short value;
    int saved;
    saved = OS_DisableIrq();
    if (data_021a8c4c) {
        p = data_021a8c4c->p;
        func_020927e4(&p->h_86, 2);
        value = p->h_86;
    } else {
        value = 0;
    }
    OS_RestoreIrq(saved);
    return value;
}

