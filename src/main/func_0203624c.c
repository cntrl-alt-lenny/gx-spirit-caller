extern void func_02036080(void *p, int v);

struct S0203624c {
    char pad00[0x5c];
    void *f5c;       /* 0x5c */
    char pad60[0x6a-0x60];
    signed char f6a; /* 0x6a */
};

void func_0203624c(struct S0203624c *p, int v) {
    void *h;
    if (!p) return;
    if (p->f6a < 0) return;
    if (v < 0) { v = 0; p->f5c = (void *)v; }
    h = p->f5c;
    if (h != 0)
        func_02036080(h, v);
    func_02036080(p, v);
}
