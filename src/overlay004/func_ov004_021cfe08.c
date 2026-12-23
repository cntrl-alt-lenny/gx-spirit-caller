typedef unsigned short u16;
typedef unsigned int u32;
typedef struct { void *vtable; int a,b,state; } Object;
typedef struct { char pad[0x54]; } state_0208205c_t;
typedef struct { char pad[0x18]; unsigned char f_18; } state_0208539c_t;
typedef struct { char pad[0x18]; unsigned char f_18; } state_020853dc_t;
typedef struct { char pad[0xc]; u16 h_c; } state_chain_t;
extern int func_0208cf58(void),func_0208cf44(void),func_0208cf20(void),func_0208cefc(void),func_0208cee8(void),func_0208ced4(void);
extern void func_0208da2c(int);
extern void func_0208d7ac(u16),func_0208d4f0(u16),func_0208d3fc(u16);
extern void func_0208c8cc(u32,u32,u32);
extern void func_0208e5ec(int,int,short,int,int);
extern void func_0207deb0(Object *,int,int);
extern void func_0207e124(unsigned int,int);
extern void func_0207e370(int,int);
extern void func_020931f8(void),func_0208232c(void);
extern void func_0208ecd8(int,int,int,int,int,int,int,int,int *);
extern void func_02082234(int,int,int),func_02082210(int,int,int);
extern void func_0208226c(unsigned int,int,int,int);
extern void func_02082258(unsigned int,unsigned int);
extern void SetPackedField9C(int,int,int,int,int,int);
extern void func_020822f0(void),func_02084fe0(void);
extern int func_ov000_021aae34(int);
extern void *func_020854e4(state_chain_t *);
extern void func_0208205c(state_0208205c_t *,int);
extern void func_0208539c(state_0208539c_t *,int);
extern void func_020853dc(state_020853dc_t *,int);
/* Caller supplies no arguments to this forwarding thunk. */
extern int func_02021b28();
extern int func_02021064(void);
extern void func_02001bc8(u16 *,u16,u16);
extern void func_02094550(int *,int *,unsigned int);
extern void func_0208c940(void);
extern void func_0202c948(int,int),func_0202c9c0(int),func_ov004_021d0168(int);
extern char data_02104f1c[],data_ov004_02209de0[];
typedef struct { char pad[0xfc]; u32 flags; } RenderState;
extern RenderState data_021a18b8;
extern int data_021a18c0[];
static inline void setBg1Priority(int priority) {
    *(volatile u16 *)0x0400000a = (u16)((*(volatile u16 *)0x0400000a & ~3) | priority);
}
static inline void setBg2Priority(int priority) {
    *(volatile u16 *)0x0400000c = (u16)((*(volatile u16 *)0x0400000c & ~3) | priority);
}
static inline void setBg1Control(int size, int color, int screen, int tiles) {
    *(volatile u16 *)0x0400000a = (u16)((*(volatile u16 *)0x0400000a & 0x43) | (size << 14) | (color << 7) | (screen << 8) | (tiles << 2));
}
static inline void setBg2Control(int size, int color, int screen, int tiles) {
    *(volatile u16 *)0x0400000c = (u16)((*(volatile u16 *)0x0400000c & 0x43) | (size << 14) | (color << 7) | (screen << 8) | (tiles << 2));
}
extern struct {
    char pad0[0x6028];
    Object object;
    int handle[1];
    char pad603c[0x8];
    char *text[1];
    state_0208205c_t anim;
} data_ov004_0220b500;

void func_ov004_021cfe08(void) {
    u16 colors[16];
    char *p;
    u32 slot, slot2;

    func_0208cf58(); func_0208cf44(); func_0208cf20(); func_0208cefc(); func_0208cee8(); func_0208ced4();
    func_0208da2c(0x10); func_0208d7ac(0x40); func_0208d4f0(3); func_0208d3fc(0x20);
    func_0208c8cc(1,0,1);
    *(volatile u16 *)0x04000060 &= 0xffffcffd;
    *(volatile u16 *)0x04000060 = (*(volatile u16 *)0x04000060 & ~0x3000) | 0x10;
    *(volatile u16 *)0x04000060 &= 0xcffb;
    *(volatile u16 *)0x04000060 = (*(volatile u16 *)0x04000060 & ~0x3000) | 8;
    *(volatile u32 *)0x04000540 = 2;
    *(volatile u32 *)0x04000580 = 0xbfff0000;
    func_0208e5ec(0,0,0x7fff,0x3f,0);
    func_0207deb0(&data_ov004_0220b500.object,*(int *)(data_02104f1c+0x1c),4);
    func_0207e124(2,1); func_0207e370(0x4000,1);
    func_020931f8(); func_0208232c();
    func_0208ecd8(0,0xc0000,0,0x100000,-0x400000,0x400000,0x400000,0,data_021a18c0);
    data_021a18b8.flags &= ~0x50;
    func_02082234(0x7fff,0x7fff,1); func_02082210(0x4210,0,0);
    func_0208226c(0,0,0,-0x1000); func_02082258(0,0x7fff);
    func_0208226c(1,0x93d,-0x93d,-0x93d); func_02082258(1,0x318c);
    func_0208226c(2,-0x93d,-0x93d,-0x93d); func_02082258(2,0x318c);
    SetPackedField9C(7,0,2,0,0x1f,0x800);
    func_020822f0(); func_02084fe0();
    *(volatile u16 *)0x04000008 = (*(volatile u16 *)0x04000008 & ~3) | 2;
    slot = (u32)data_ov004_0220b500.handle;
    *(int *)slot = func_ov000_021aae34((int)data_ov004_02209de0);
    p = func_020854e4((state_chain_t *)*(int *)slot);
    slot2 = (u32)data_ov004_0220b500.text;
    *(char **)slot2 = p + *(int *)(p + *(u16 *)(p+0xe) + 0xc);
    func_0208205c(&data_ov004_0220b500.anim,(int)*(char **)slot2);
    func_0208539c((state_0208539c_t *)*(char **)slot2,3);
    func_020853dc((state_020853dc_t *)*(char **)slot2,3);
    *(volatile u32 *)0x04000000 = (*(volatile u32 *)0x04000000 & ~0x1f00) | 0x300;
    func_02021b28();
    *(volatile u32 *)0x04000540 = 2;
    func_02021064();
    setBg1Priority(0);
    setBg1Control(0, 0, 14, 0);
    setBg2Priority(0);
    setBg2Control(0, 0, 15, 0);
    func_02001bc8(colors,0x3860,0x779b);
    func_02094550((int *)colors,(int *)0x050001e0,0x20);
    func_0208c940();
    *(volatile u32 *)0x04001000 |= 0x10000;
    func_0202c948(1,2); func_0202c9c0(1); func_ov004_021d0168(0);
}
