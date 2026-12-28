/* InitCharCanvas: scatter the marshalled arg block into a struct in the asm's
 * exact store order. r0 dst, r1 a, r2 b, r3 c, then 4 stack words at sp+0/4/8/c
 * (the caller-pushed extra args) plus packed byte at sp+0 -> dst+0xc. */
struct CharCanvas {
    void *f0;    /* +0x00 <- r1 */
    int   f4;    /* +0x04 <- r2 */
    int   f8;    /* +0x08 <- r3 */
    unsigned char fc; /* +0x0c <- (byte) sp+0 */
    unsigned char pad_d[3];
    int   f10;   /* +0x10 <- sp+0x10 */
    void (*f14)(void *, void *, int, int, int, void *);   /* +0x14 <- sp+0x4 */
    void (*f18)(void *, unsigned int);   /* +0x18 <- sp+0x8 */
    void (*f1c)(void *, unsigned int, int, int, int, int);   /* +0x1c <- sp+0xc */
};

void InitCharCanvas(struct CharCanvas *dst, void *a, int b, int c, int p0,
        void (*draw)(void *, void *, int, int, int, void *),
        void (*clear)(void *, unsigned int),
        void (*clearArea)(void *, unsigned int, int, int, int, int), int p10) {
    dst->f4 = b;
    dst->f8 = c;
    dst->fc = (unsigned char)p0;
    dst->f0 = a;
    dst->f14 = draw;
    dst->f18 = clear;
    dst->f1c = clearArea;
    dst->f10 = p10;
}
