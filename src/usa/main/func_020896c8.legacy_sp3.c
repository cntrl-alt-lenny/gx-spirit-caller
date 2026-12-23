struct Pool { void *heap; char list[0x10]; };

extern void func_0207d0d0(void *list, int size);
extern int func_02089680(struct Pool *p);

int func_020896c8(struct Pool *p, void *heap)
{
    func_0207d0d0(p->list, 0xc);
    p->heap = heap;
    if (func_02089680(p) != 0) {
        return 1;
    }
    return 0;
}
