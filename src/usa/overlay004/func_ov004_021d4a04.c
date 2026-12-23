#include "../game/ov004_core.h"

typedef struct {
    char pad0[0xeac];
    unsigned int flags;
} Ctx;
extern char data_ov004_02291388[];
extern Ctx *func_02032638(void);
extern char *func_0202c06c(int id);
extern int func_ov004_021d86ac(void *p, char *value, int flags);
extern int func_ov004_021d3c4c(void *rec, int flags);
extern void func_ov004_021d8be4(void *rec);

static inline int take_flag(Ov004State *p) {
    int result;
    if (p->entered != 0) {
        p->entered = 0;
        result = 1;
    } else result = 0;
    return result;
}
static inline int test_200(void) {
    if (func_02032638()->flags & 0x200) return 1;
    return 0;
}
static inline int test_100(void) {
    if (func_02032638()->flags & 0x100) return 1;
    return 0;
}

static inline void arm(Ov004State *p) {
    p->entered = 1;
    p->step = 0;
}
static inline void flush(void) {
    func_ov004_021d8be4(data_ov004_02291388);
}

void func_ov004_021d4a04(Ov004State *p) {
    if (take_flag(p)) {
        func_ov004_021d86ac(data_ov004_02291388, func_0202c06c(0x66a), 0);
    }
    if (test_200()) return;
    if (test_100()) {
        func_ov004_021d3c4c(p, 2);
        func_02032638()->flags &= ~0x100;
        p->state = 0x12;
        arm(p);
    } else {
        p->state = 0x12;
        arm(p);
    }
    flush();
}
