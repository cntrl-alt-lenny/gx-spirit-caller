typedef struct {
    void *task;
    short count;
    unsigned short limit;
    unsigned char pad8;
    unsigned char busy;
} Work;

extern Work *data_ov004_02293c80;
extern void func_ov004_021fea64(void *task, void *arg);
extern void *func_ov004_02200b60(int type, void (*func)(void *, void *), void *arg, int prio);

int func_ov004_021feaa8(int limit)
{
    Work *work = data_ov004_02293c80;

    if (work->busy != 0) {
        return 0;
    }
    work->task = func_ov004_02200b60(1, func_ov004_021fea64, work, 0xc8);
    work->count = 0;
    work->limit = limit;
    work->busy = 1;
    return 1;
}
