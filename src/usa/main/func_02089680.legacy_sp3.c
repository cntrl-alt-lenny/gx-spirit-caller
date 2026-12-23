struct Pool { void *heap; char list[0x10]; };

extern void *func_0207d9cc(void *heap, int size, int align);
extern int func_02089704(void *blk);
extern void func_0207d044(char *list, void *blk);

int func_02089680(struct Pool *p)
{
    void *blk = func_0207d9cc(p->heap, 0x14, 4);
    if (blk == 0) {
        return 0;
    }
    func_02089704(blk);
    func_0207d044(p->list, blk);
    return 1;
}
