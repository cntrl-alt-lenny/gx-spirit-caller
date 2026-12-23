struct Ent { char pad0[0xc]; char list[0x18]; };
struct Blk { char pad0[8]; void *f8; int fc; int f10; };

extern struct Ent data_021a4bd4[];
extern void func_02087558(void);
extern struct Blk *func_02089714(void *pool, int size, int p3, int p4, int p5);
extern void *func_02089850(void *ptr, int size);
extern void func_0207d044(char *list, struct Blk *b);

int func_02087e4c(int idx, void *pool, int size)
{
    struct Blk *b;
    void *r;
    b = func_02089714(pool, size + 0x14, (int)func_02087558, 0, 0);
    if (b == 0) {
        return 0;
    }
    b->fc = 0;
    b->f10 = idx;
    b->f8 = 0;
    r = func_02089850((char *)b + 0x14, size);
    if (r == 0) {
        return 0;
    }
    b->f8 = r;
    func_0207d044(data_021a4bd4[idx].list, b);
    return 1;
}
