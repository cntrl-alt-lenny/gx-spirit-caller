/* func_02071944: p = func_020723e0(?, ?); if !p return; func_020917e8();
 * p->f8 = 0; if ((unsigned)(p->f4 - 1) > 1) return; p->f4 = 0;
 * func_020918f0(p->f0). */

typedef struct Node {
    void         *f0;       /* +0x0 (arg to func_020918f0) */
    int           f4;       /* +0x4 (ldr/str, range-guarded) */
    unsigned char f8;       /* +0x8 (strb = 0) */
} Node;

extern Node *func_020723e0(int a, int b);
extern void  func_020917e8(void);
extern void  func_020918f0(void *p);

void func_02071944(int a, int b) {
    Node *p = func_020723e0(a, b);
    if (p == 0)
        return;
    func_020917e8();
    p->f8 = 0;
    if ((unsigned)(p->f4 - 1) > 1)
        return;
    p->f4 = 0;
    func_020918f0(p->f0);
}
