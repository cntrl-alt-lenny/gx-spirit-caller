/* func_0209c0dc: set up the card state and start its thread.
 *
 * lockOwner and lockRef are volatile because threads share them: func_0209c280
 * sleeps until the owner is -3 (free), then takes the lock and counts it up,
 * and func_0209c1dc, run by the holder, counts down and frees it.
 * func_0209c280 already declares the owner volatile for the same reason. */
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

extern CardCommon data_021a84c0;
extern CardArg data_021a8460;
extern char data_021a8ae0[];
extern void func_02094504(unsigned int v, void *p, unsigned int n);
extern void func_02092904(void *p, unsigned int n);
extern void func_02094688(const void *src, void *dst, unsigned int n);
extern void func_02091d24(void *t, void *fn, void *arg, void *stack, int size, int prio);
extern void func_020919d8(void *t);
extern void func_02096434(int a, void *fn);
extern void func_0209c090(int a);
extern void func_0209d3dc(void);
extern void func_0209d438(void);

static inline void FillMem(void *dst, unsigned int value, unsigned int size) {
    func_02094504(value, dst, size);
}

static inline void InitQueue(ThreadQueue *q) {
    q->head = q->tail = 0;
}

void func_0209c0dc(void) {
    CardCommon *p = &data_021a84c0;
    p->lockOwner = -3;
    p->lockRef = 0;
    p->lockTarget = 0;
    p->cmd = &data_021a8460;
    FillMem(&data_021a8460, 0, sizeof(data_021a8460));
    func_02092904(&data_021a8460, sizeof(data_021a8460));
    if (*(unsigned short *)0x027ffc40 != 2) {
        func_02094688((void *)0x027ffe00, (void *)0x027ffa80, 0x160);
    }
    InitQueue(&p->lockQueue);
    InitQueue(&p->busyQueue);
    p->priority = 4;
    func_02091d24(p->thread, func_0209d3dc, 0, data_021a8ae0, 0x400, p->priority);
    func_020919d8(p->thread);
    func_02096434(0xb, func_0209d438);
    if (*(unsigned short *)0x027ffc40 != 2) {
        func_0209c090(1);
    }
}
