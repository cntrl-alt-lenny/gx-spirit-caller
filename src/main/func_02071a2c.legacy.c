/* func_02071a2c: p = func_020724c8(?, ?); if !p return; func_020918d0();
 * p->f8 = 0; if ((unsigned)(p->f4 - 1) > 1) return; p->f4 = 0;
 * func_020919d8(p->f0). */

typedef struct Node {
    void         *f0;       /* +0x0 (arg to func_020919d8) */
    int           f4;       /* +0x4 (ldr/str, range-guarded) */
    unsigned char f8;       /* +0x8 (strb = 0) */
} Node;

extern Node *func_020724c8(int a, int b);
extern void  func_020918d0(void);
extern void  func_020919d8(void *p);

void func_02071a2c(int a, int b) {
    Node *p = func_020724c8(a, b);
    if (p == 0)
        return;
    func_020918d0();
    p->f8 = 0;
    if ((unsigned)(p->f4 - 1) > 1)
        return;
    p->f4 = 0;
    func_020919d8(p->f0);
}
