typedef unsigned int u32;
typedef unsigned short u16;
typedef int fx32;
typedef struct { int index; u32 count; } State;
typedef struct { char pad[0xb88]; int mode; u32 entry; char gap[0xc]; int flag; } Duel;
typedef struct { char pad[0xcf0]; int value; char gap[0x10]; int mode; int other; int flag; } Context;
extern State data_ov002_022d0e4c;
extern Duel data_02103fcc;
extern Context data_ov002_022d008c;
extern u32 data_0210671c[], data_02106724[];
extern char data_ov002_022cd65c[], data_02104c04[];
/* Copy32's assembly body takes source, destination and byte count. */
extern void Copy32(const void *, void *, unsigned int);
extern void func_0208c79c(unsigned short *a0, int a1);
extern void func_020057e4(void (*callback)(void));
extern void func_02094410(u32 value, void *dst, u32 size);
extern int func_02021064(void);
extern void func_0200ad74(void);
extern void func_0202c460(void);
extern void func_0202aeec(void);
extern void func_02001b84(void);
extern void func_020068fc(void);
extern void func_0208c7e4(u32 a, u32 b, u32 c);
extern void func_0208c7c8(unsigned int v);
extern int func_02036540(unsigned int id, int arg);
extern void func_0208e2f4(u16 *ptr, fx32 a, fx32 brightness);
extern void func_020139c8(int x);
extern void func_020057c0(void *arg);
extern int func_020125e8(void);
int func_ov002_0229aa5c(void) {
    data_ov002_022d0e4c.count++;
    if (data_ov002_022d0e4c.count < 16) {
        func_0208c79c((u16 *)0x0400006c, -data_ov002_022d0e4c.count);
        func_0208c79c((u16 *)0x0400106c, -data_ov002_022d0e4c.count);
        return 0;
    }
    *(volatile u32 *)0x04000000 &= ~0xe000;
    *(volatile u32 *)0x04001000 &= ~0xe000;
    *(volatile u32 *)0x04000000 &= ~0x1f00;
    *(volatile u32 *)0x04001000 &= ~0x1f00;
    func_020057e4(0);
    func_02094410(0, (void *)0x05000000, 0x400);
    func_02094410(0, (void *)0x05000400, 0x400);
    func_02021064();
    func_0200ad74();
    func_0202c460();
    func_0202aeec();
    func_02001b84();
    func_020068fc();
    Copy32(data_ov002_022cd65c, data_02104c04, 0x22c);
    func_0208c7e4(1,0,1);
    func_0208c7c8(0);
    *(volatile u32 *)0x04000014 = 0;
    *(volatile u32 *)0x04000018 = 0;
    *(volatile u32 *)0x0400001c = 0;
    *(volatile u32 *)0x04001010 = 0;
    *(volatile u32 *)0x04001014 = 0;
    *(volatile u32 *)0x04001018 = 0;
    *(volatile u32 *)0x0400101c = 0;
    func_02036540(0x08f00001,0);
    func_02036540(0x08f00000,0);
    func_0208e2f4((volatile u16 *)0x04000050,0x3f,-16);
    func_0208e2f4((volatile u16 *)0x04001050,0x3f,-16);
    func_0208c79c((u16 *)0x0400006c,0);
    func_0208c79c((u16 *)0x0400106c,0);
    if (data_02103fcc.mode == 3) {
        u32 entry = data_02103fcc.entry;
        data_0210671c[entry >> 5] |= 1u << (entry & 31);
        if (data_02103fcc.flag == 1)
            data_02106724[entry >> 5] |= 1u << (entry & 31);
    }
    if (data_ov002_022d008c.flag == 0 && data_ov002_022d008c.mode != 3)
        func_020139c8(data_ov002_022d008c.value << 1);
    func_020057c0(func_020125e8);
    return 0;
}
