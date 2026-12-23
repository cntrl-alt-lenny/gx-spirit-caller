typedef unsigned int u32;
typedef unsigned short u16;
typedef struct Obj {
    void *resource;
    u32 unused;
    u32 dest;
    int offset;
    u16 size, pad;
    u16 layer:4, enabled:1, rest14:11;
    u16 pad16;
    unsigned px:7, py:7, mode:3, rest18:15;
    unsigned a:8, b:8, rest1c:16;
    u32 unk20, unk24;
} Obj;
extern char data_ov004_02209e10[], data_ov004_02209e88[];
extern void func_ov004_021cfe08(void);
extern void func_ov004_021d0168(int);
extern void *func_02006c0c(void *, int, int);
extern int func_0201d47c(Obj *o);
extern int func_0201e5b8(Obj *o);
extern void Task_Invoke(void *p);
extern int func_0208e014(void);
extern void *func_0208dd9c(void);
extern void func_02094550(int *src, int *dst, unsigned int count);
extern void func_02094504(int value, void *dest, unsigned int count);
static inline void layers(volatile u32 *reg, u32 mask) {
    u32 bits = (*reg & 0x1f00) >> 8;
    *reg = (*reg & ~0x1f00) | ((bits | mask) << 8);
}
extern struct {
    char pad0[0x54d8];
    int tiles[1];
} data_ov004_0220b500;

void func_ov004_021d3390(void) {
    Obj a;
    Obj b;
    void *resource;
    func_ov004_021cfe08();
    *(volatile u16 *)0x0400000e = (*(volatile u16 *)0x0400000e & ~3) | 3;
    *(volatile u32 *)0x0400001c = 0;
    *(volatile u16 *)0x0400000e = (*(volatile u16 *)0x0400000e & 0x43) | 0xd88;
    func_0201d47c(&a);
    a.resource = func_02006c0c(data_ov004_02209e10,4,0);
    a.layer = 3;
    a.offset = 0x1800;
    a.mode = 3;
    resource = data_ov004_0220b500.tiles;
    a.dest = (u32)resource;
    a.enabled = 1;
    a.size = 0;
    func_0201e5b8(&a);
    Task_Invoke(a.resource);
    func_02094550(resource,(int *)func_0208e014(),0x600);
    *(volatile u16 *)0x0400100e = (*(volatile u16 *)0x0400100e & ~3) | 3;
    *(volatile u32 *)0x0400101c = 0;
    *(volatile u16 *)0x0400100e = (*(volatile u16 *)0x0400100e & 0x43) | 0x604;
    func_02094504(0,func_0208dd9c(),0x40);
    resource = func_02006c0c(data_ov004_02209e88,4,0);
    func_0201d47c(&b);
    b.resource = resource;
    b.layer = 8;
    b.offset = 0x40;
    b.dest = 0;
    b.enabled = 0;
    b.size = 0x100;
    func_0201e5b8(&b);
    Task_Invoke(resource);
    layers((volatile u32 *)0x04000000,8);
    {
        volatile u32 *reg = (volatile u32 *)0x04001000;
        u32 bits = (*reg & 0x1f00) >> 8;
        bits &= ~4;
        *reg = (*reg & ~0x1f00) | ((bits | 8) << 8);
    }
    ((int *)&data_ov004_0220b500)[0] = 0;
    func_ov004_021d0168(1);
}
