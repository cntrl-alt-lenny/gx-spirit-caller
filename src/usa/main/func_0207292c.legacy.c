extern int func_02073cb8(const unsigned short *, const unsigned short *);
extern void func_02073444(void *, unsigned int, int);
extern void func_02072ae4(char *);
extern unsigned int data_0219ee3c;
extern unsigned short data_0219ee4c[];
extern unsigned char data_0219ede4;
void func_0207292c(char *p, unsigned int size) {
    unsigned short op, a, b, c, d;
    unsigned int src, dst;
    int same, target;
    if (size < 0x1c) return;
    if (func_02073cb8((unsigned short *)(p + 8), data_0219ee4c) == 0) return;
    if (data_0219ee3c == 0) return;
    if (*(unsigned short *)p != 0x100) return;
    if (*(unsigned short *)(p + 2) != 8) return;
    if (*(unsigned short *)(p + 4) != 0x406) return;
    op = *(unsigned short *)(p + 6);
    op = (op >> 8) | (op << 8);
    if (op != 1 && op != 2) return;
    a = *(unsigned short *)(p + 0xe);
    b = *(unsigned short *)(p + 0x10);
    a = (a >> 8) | (a << 8);
    b = (b >> 8) | (b << 8);
    src = ((unsigned int)a << 16) | b;
    c = *(unsigned short *)(p + 0x18);
    d = *(unsigned short *)(p + 0x1a);
    c = (c >> 8) | (c << 8);
    d = (d >> 8) | (d << 8);
    dst = ((unsigned int)c << 16) | d;
    same = src == data_0219ee3c;
    target = data_0219ee3c == dst;
    if (!same) func_02073444(p + 8, src, target);
    if (op == 1 && target) { func_02072ae4(p); return; }
    if (op == 2 && target && same) data_0219ede4 = 1;
}
