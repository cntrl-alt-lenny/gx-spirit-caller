/* func_ov004_021fe510: reserve a run of sprite entries on one screen. Looks for
 * a gap from the front or the back of that screen's sorted list and links the
 * new block in there; halts if there is no room. */

typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u32 attr01;
    u32 attr23;
} ObjAttr;

typedef struct ObjBlock {
    struct ObjBlock *prev;
    struct ObjBlock *next;
    ObjAttr *objs;
    u8 count;
} ObjBlock;

typedef struct {
    ObjAttr buffer[0x40];
    ObjBlock head;
    ObjBlock tail;
    void *task;
    void *pool;
} ObjScreen;

extern ObjScreen *data_ov004_02293c74;

extern u32 func_020905dc(u32 mask);
extern u32 func_02090624(u32 mask);
extern void func_02093bfc(void);
extern void *func_ov004_021fe914(void *pool);
extern void func_ov004_02200224(ObjBlock *next, ObjBlock *block);

ObjBlock *func_ov004_021fe510(int screen, int count, int fromHead) {
    ObjBlock *block;
    ObjBlock *cur;
    u32 irq;

    block = func_ov004_021fe914(data_ov004_02293c74[screen].pool);
    irq = func_020905dc(1);

    if (fromHead) {
        for (cur = &data_ov004_02293c74[screen].head;
             cur != &data_ov004_02293c74[screen].tail;) {
            ObjBlock *next = cur->next;
            ObjAttr *start = cur->objs + cur->count;
            ObjAttr *end = next->objs;

            if (start + count <= end) {
                block->objs = start;
                func_ov004_02200224(next, block);
                break;
            }
            cur = next;
        }
        if (cur == &data_ov004_02293c74[screen].tail) {
            func_02093bfc();
        }
    } else {
        for (cur = &data_ov004_02293c74[screen].tail;
             cur != &data_ov004_02293c74[screen].head;) {
            ObjBlock *prev = cur->prev;
            ObjAttr *start = prev->objs + prev->count;
            ObjAttr *end = cur->objs - count;

            if (end >= start) {
                block->objs = end;
                func_ov004_02200224(cur, block);
                break;
            }
            cur = prev;
        }
        if (cur == &data_ov004_02293c74[screen].head) {
            func_02093bfc();
        }
    }
    func_02090624(irq);
    block->count = count;
    return block;
}
