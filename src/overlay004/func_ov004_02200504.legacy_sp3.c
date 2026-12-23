/* func_ov004_02200504: reserve a run of character blocks on one screen. Looks
 * for a gap from the front or the back of that screen's sorted list and links
 * the new block in there; halts if there is no room. The position found is
 * also written to outPos. */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct CharBlock {
    struct CharBlock *prev;
    struct CharBlock *next;
    u16 pos;
    u16 count;
} CharBlock;

typedef struct {
    u8 unused[0x180];
    CharBlock head;
    CharBlock tail;
    void *list;
    void *pool;
} CharScreen;

extern CharScreen *data_ov004_02293cb4;

extern u32 func_020905dc(u32 mask);
extern u32 func_02090624(u32 mask);
extern void func_02093bfc(void);
extern void *func_ov004_021fe914(void *pool);
extern void func_ov004_02200224(CharBlock *next, CharBlock *block);

CharBlock *func_ov004_02200504(int screen, int size, int fromHead, int *outPos) {
    CharBlock *block;
    CharBlock *cur;
    u32 irq;
    int count;

    block = func_ov004_021fe914(data_ov004_02293cb4[screen].pool);
    count = ((size + 3) & ~3) >> 2;
    block->count = count;
    irq = func_020905dc(1);

    if (fromHead) {
        for (cur = &data_ov004_02293cb4[screen].head;
             cur != &data_ov004_02293cb4[screen].tail;) {
            CharBlock *next = cur->next;
            int start = cur->pos + cur->count;
            int end = next->pos;

            if (start + count <= end) {
                block->pos = start;
                func_ov004_02200224(next, block);
                break;
            }
            cur = next;
        }
        if (cur == &data_ov004_02293cb4[screen].tail) {
            func_02093bfc();
        }
    } else {
        for (cur = &data_ov004_02293cb4[screen].tail;
             cur != &data_ov004_02293cb4[screen].head;) {
            CharBlock *prev = cur->prev;
            int start = prev->pos + prev->count;
            int end = cur->pos - count;

            if (end >= start) {
                block->pos = end;
                func_ov004_02200224(cur, block);
                break;
            }
            cur = prev;
        }
        if (cur == &data_ov004_02293cb4[screen].head) {
            func_02093bfc();
        }
    }
    *outPos = block->pos;
    func_02090624(irq);
    return block;
}
