typedef struct {
    char pad0[0x30];
    int state;
    int pad34;
    int armed;
    int timer;
} Rec;
typedef struct {
    char pad0[0xeb4];
    unsigned int flags;
} Ctx;
extern char data_ov004_022915e8[];
extern Ctx *func_0203268c(void);
extern int func_0202c0c0(int id);
extern int func_ov004_021d8798(void *p, int value, int flags);
extern int func_ov004_021d3d2c(void *rec, int flags);
extern void func_ov004_021d8cd0(void *rec);

static inline int take_flag(Rec *p) {
    int result;
    if (p->armed != 0) {
        p->armed = 0;
        result = 1;
    } else result = 0;
    return result;
}
static inline int test_200(void) {
    if (func_0203268c()->flags & 0x200) return 1;
    return 0;
}
static inline int test_100(void) {
    if (func_0203268c()->flags & 0x100) return 1;
    return 0;
}

static inline void arm(Rec *p) {
    p->armed = 1;
    p->timer = 0;
}
static inline void flush(void) {
    func_ov004_021d8cd0(data_ov004_022915e8);
}

void func_ov004_021d4ae4(Rec *p) {
    if (take_flag(p)) {
        func_ov004_021d8798(data_ov004_022915e8, func_0202c0c0(0x66a), 0);
    }
    if (test_200()) return;
    if (test_100()) {
        func_ov004_021d3d2c(p, 2);
        func_0203268c()->flags &= ~0x100;
        p->state = 0x12;
        arm(p);
    } else {
        p->state = 0x12;
        arm(p);
    }
    flush();
}
