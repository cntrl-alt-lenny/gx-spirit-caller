/* func_0209bfe8: set up the card state and start its thread.
 *
 * lockOwner and lockRef are volatile because threads share them: func_0209c18c
 * sleeps until the owner is -3 (free), then takes the lock and counts it up,
 * and func_0209c0e8, run by the holder, counts down and frees it.
 * func_0209c18c already declares the owner volatile for the same reason. */
typedef struct {
    int words[24];
} CardArg;

typedef struct {
    void *head;
    void *tail;
} ThreadQueue;

typedef struct {
    CardArg *cmd;
    int field_4;
    volatile int lockOwner;
    volatile int lockRef;
    ThreadQueue lockQueue;
    int lockTarget;
    char pad_1c[0x28];
    char thread[0xc4];
    int priority;
    ThreadQueue busyQueue;
} CardCommon;

extern CardCommon data_021a83e0;
extern CardArg data_021a8380;
extern char data_021a8a00[];
extern void func_02094410(unsigned int v, void *p, unsigned int n);
extern void func_0209281c(void *p, unsigned int n);
extern void func_02094688(const void *src, void *dst, unsigned int n);
extern void func_02091c3c(void *t, void *fn, void *arg, void *stack, int size, int prio);
extern void func_020918f0(void *t);
extern void func_02096340(int a, void *fn);
extern void func_0209bf9c(int a);
extern void func_0209d2e8(void);
extern void func_0209d344(void);

static inline void FillMem(void *dst, unsigned int value, unsigned int size) {
    func_02094410(value, dst, size);
}

static inline void InitQueue(ThreadQueue *q) {
    q->head = q->tail = 0;
}

void func_0209bfe8(void) {
    CardCommon *p = &data_021a83e0;
    p->lockOwner = -3;
    p->lockRef = 0;
    p->lockTarget = 0;
    p->cmd = &data_021a8380;
    FillMem(&data_021a8380, 0, sizeof(data_021a8380));
    func_0209281c(&data_021a8380, sizeof(data_021a8380));
    if (*(unsigned short *)0x027ffc40 != 2) {
        func_02094688((void *)0x027ffe00, (void *)0x027ffa80, 0x160);
    }
    InitQueue(&p->lockQueue);
    InitQueue(&p->busyQueue);
    p->priority = 4;
    func_02091c3c(p->thread, func_0209d2e8, 0, data_021a8a00, 0x400, p->priority);
    func_020918f0(p->thread);
    func_02096340(0xb, func_0209d344);
    if (*(unsigned short *)0x027ffc40 != 2) {
        func_0209bf9c(1);
    }
}
