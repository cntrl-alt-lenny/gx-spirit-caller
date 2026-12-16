typedef unsigned short u16;

typedef struct {
    u16 pending;
    u16 received;
    char data[0x1fc];
} Block;

typedef struct Grid {
    Block blocks[4];
    u16 values[4];
    u16 index;
    u16 next;
    u16 field80c;
    u16 mask;
    u16 stride;
    char pad812[6];
    u16 mode;
} Grid;

/* The IRQ primitive returns the saved mask in r0. */
extern int OS_DisableIrq(void);
extern void OS_RestoreIrq(int unused0);
extern int func_0209f8c8(Grid *g, int a1, int a2, int bits);
extern void func_020944a4(int unused0, int unused1, int unused2);
extern void func_0209448c(int unused0, int unused1, int unused2);

void func_0209fae4(Grid *g, int bit, void *src) {
    u16 mask = 1 << bit;
    u16 index;
    int dst;
    int irq;

    if (!(g->mask & mask)) return;
    index = g->index;
    if (!(mask & g->blocks[index].pending)) {
        if (g->mode != 1) return;
        index = (index + 1) & 3;
        if (!(mask & g->blocks[index].pending)) return;
    }
    dst = func_0209f8c8(g, g->mask, (int)g->blocks[index].data, bit);
    if (src) func_020944a4((int)src, dst, g->stride);
    else func_0209448c(0, dst, g->stride);

    irq = OS_DisableIrq();
    g->blocks[index].pending &= ~mask;
    g->blocks[index].received |= mask;
    OS_RestoreIrq(irq);
}
