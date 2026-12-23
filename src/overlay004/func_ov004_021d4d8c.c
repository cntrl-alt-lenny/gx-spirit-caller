extern int func_0202c0c0(int);
extern int func_ov004_021d8798(void *, int, int);
struct Msg { int mode; };
extern struct Msg data_ov004_022915e8;

static inline int take_flag(char *p) {
    int result;
    if (*(int *)(p + 0x38) != 0) {
        *(int *)(p + 0x38) = 0;
        result = 1;
    } else result = 0;
    return result;
}
static inline int is_busy(struct Msg *m) {
    return m->mode != 0;
}
static inline void state(char *p, int v) {
    *(int *)(p + 0x30) = v;
    *(int *)(p + 0x38) = 1;
    *(int *)(p + 0x3c) = 0;
}
int func_ov004_021d4d8c(char *p) {
    int busy;
    if (take_flag(p)) {
        func_ov004_021d8798(&data_ov004_022915e8, func_0202c0c0(0x66b), 0x12);
    }
    busy = is_busy(&data_ov004_022915e8);
    if (busy) return busy;
    state(p, 0x18);
    return 0;
}
