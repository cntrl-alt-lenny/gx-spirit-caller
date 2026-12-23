/* func_02033808 — branchless flag toggle then tail-call */

typedef struct {
    unsigned char _pad_00[0xeb4];
    unsigned int flags;   /* +0xeb4 */
} Obj_02033808;

extern int func_02032d58(Obj_02033808 *p);

int func_02033808(Obj_02033808 *p, int set)
{
    p->flags = set ? (p->flags | 0x40000) : (p->flags & ~0x40000);
    return func_02032d58(p);
}
