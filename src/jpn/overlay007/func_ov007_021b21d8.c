typedef unsigned int u32;
typedef unsigned short u16;
typedef struct { unsigned low:8; unsigned layers:5; unsigned middle:3; unsigned enabled:1; unsigned rest:15; } Display;
extern void func_02094410(u32, void *, u32);
extern void func_02005910(void);
extern void func_0208d0fc(int);
extern int func_0208cba8(void);
extern void func_0208d944(int);
extern void func_0208d408(int);
extern void func_0208d314(int);
extern void func_0208d050(int);
extern void func_0208cfd4(int);
extern void func_0208cf48(int);
extern void func_0208cebc(int);
extern void func_0208c7e4(u32,u32,u32);
extern void func_0208c7c8(unsigned int);
extern void func_0208c858(void);
extern void func_0200195c(int,int,int);
extern void func_02001d48(int);
extern int func_0202ada4(int);
extern void func_0202adc8(int);
extern void func_0202c01c(int);
extern int func_02021010(void);
extern int func_0202113c(int,int);
extern int func_02021160(int,int);
extern void func_0200acf0(int);
extern int func_0200f838(u16,u16,u32,u32,u32);
extern void func_020057ac(int,int);
extern int func_ov007_021b2468(void *);
extern int func_ov007_021b2998(void *);
extern char data_02103cc0[], data_020c3d68[];
extern char data_ov007_021b33c4[], data_ov007_021b3388[], data_ov007_022333d0[], data_ov007_0223342c[];
int func_ov007_021b21d8(void) {
    volatile Display *display = (volatile Display *)0x4001000;
    int *first = (int *)data_02103cc0;
    int *second = (int *)data_020c3d68;
    func_02094410(0xc0,(void *)0x7000000,0x400);
    func_02094410(0xc0,(void *)0x7000400,0x400);
    func_02094410(0,(void *)0x5000000,0x400);
    func_02094410(0,(void *)0x5000400,0x400);
    func_02005910();
    func_0208d0fc(0x1ff);
    func_02094410(0,(void *)0x6800000,0xa4000);
    func_0208cba8();
    func_0208d944(0x60);
    func_0208d408(3);
    func_0208d314(0x10);
    func_0208d050(4);
    func_0208cfd4(8);
    func_0208cf48(0x80);
    func_0208cebc(0x100);
    *(u16 *)0x4000304 |= 0x8000;
    func_0208c7e4(1,0,1);
    func_0208c7c8(0);
    ((Display *)0x4000000)->layers = 0;
    func_0208c858();
    display->layers = 0;
    display->enabled = 1;
    *first = 1;
    *second = 0;
    func_0200195c(4,(int)data_ov007_021b33c4,0x80000);
    func_02001d48(0);
    func_0202ada4((int)data_ov007_021b3388);
    func_0202adc8(0);
    func_0202c01c(0);
    func_02021010();
    func_0202113c(2,1);
    func_02021160(3,8);
    func_0200acf0(8);
    func_0200f838(3,0x10,0x18000,0,0x3000);
    func_020057ac(0x14,1);
    func_ov007_021b2468(data_ov007_022333d0);
    func_ov007_021b2998(data_ov007_0223342c);
    return 1;
}
















