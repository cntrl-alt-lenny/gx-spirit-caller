typedef struct {
    int          f_0;
    volatile int f_4;
    int          f_8;
    int          f_c;
} state_021_4clear_t;

void OS_InitMutex(state_021_4clear_t *p) {
    p->f_4 = 0;
    p->f_0 = p->f_4;
    p->f_8 = 0;
    p->f_c = 0;
}
