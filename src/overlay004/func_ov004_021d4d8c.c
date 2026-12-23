#include "game/ov004_core.h"

extern char *func_0202c0c0(int id);
extern int func_ov004_021d8798(void *, char *, int);
struct Msg { int mode; };
extern struct Msg data_ov004_022915e8;

static inline int take_flag(Ov004State *p) {
    int result;
    if (p->entered != 0) {
        p->entered = 0;
        result = 1;
    } else result = 0;
    return result;
}
static inline int is_busy(struct Msg *m) {
    return m->mode != 0;
}
static inline void state(Ov004State *p, int v) {
    p->state = v;
    p->entered = 1;
    p->step = 0;
}
int func_ov004_021d4d8c(Ov004State *p) {
    int busy;
    if (take_flag(p)) {
        func_ov004_021d8798(&data_ov004_022915e8, func_0202c0c0(0x66b), 0x12);
    }
    busy = is_busy(&data_ov004_022915e8);
    if (busy) return busy;
    state(p, 0x18);
    return 0;
}
