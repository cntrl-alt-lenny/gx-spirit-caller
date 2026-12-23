#include <nitro/mi.h>

typedef unsigned short u16;
typedef int fx32;
typedef struct { char pad[0xd0]; int f_d0, f_d4, f_d8; } State;
typedef struct { char pad[0x2c]; int f2c; char gap[0xb58]; int mode, entry; char gap2[0x2c]; int x, y; } Duel;
typedef struct { int a,b; } Pair_ov002_022bdb18;
typedef struct { Pair_ov002_022bdb18 pairs[16]; int last; } T_ov002_022bdb18;
extern State data_ov002_022d0e4c;
extern Duel data_02103fcc;
extern char data_02104c04[], data_ov002_022cd65c[];
extern int data_ov002_022d1a84;
extern char data_ov002_022d1a9c[], data_ov002_022d1a18[], data_ov002_022d0f34[];
extern T_ov002_022bdb18 data_ov002_022d281c;
extern int data_ov002_022d1320[];
extern char data_ov002_022d1330[],data_ov002_022d1a04[],data_ov002_022d1968[],data_ov002_022d19bc[],data_ov002_022d10dc[];
extern void func_ov002_022b51b4(int *p);
extern void func_ov002_022b5480(void *p);
extern void func_ov002_022bda08(T_ov002_022bdb18 *p);
extern void func_ov002_022b2e78(char *o);
extern int func_ov002_0229cf8c(int a,int unused1,int unused2,int d);
extern void func_ov002_022a36b4(int *p);
extern void func_ov002_022a5bec(void *p);
extern void func_ov002_022afea8(void *arg0);
extern void func_ov002_022aab84(void *p);
extern void func_ov002_022ae678(void *p);
extern void func_ov002_0229f46c(void *p);
extern void func_ov002_0229a304(int flag);
extern int func_02011b58(int idx);
extern void *func_02006bf0(int entry,int a,int b);
extern int func_ov002_021ae99c(void *p);
extern void Task_InvokeLocked(void *p);
extern int func_ov002_021ae978(void);
extern int func_ov002_021ae7bc(void);
extern void func_0208e2f4(u16 *ptr,fx32 a,fx32 brightness);
extern void func_ov002_022aa67c(void *p);
extern void func_ov002_022a567c(void *p,int a,int b);
extern int func_ov002_02299c24(void);
extern int func_0203737c(int a,int b,int c,int d);
int func_ov002_0229a6d8(void) {
    void *task;
    Copy32(data_02104c04,data_ov002_022cd65c,0x22c);
    data_ov002_022d0e4c.f_d0=0;
    data_ov002_022d0e4c.f_d4 = data_ov002_022d0e4c.f_d4 < 4 ? 4 : data_ov002_022d0e4c.f_d4;
    func_ov002_022b51b4(&data_ov002_022d1a84);
    func_ov002_022b5480(data_ov002_022d1a9c);
    func_ov002_022bda08(&data_ov002_022d281c);
    func_ov002_022b2e78(data_ov002_022d1a18);
    *(int *)(data_ov002_022d1a18+0x2c)=data_02103fcc.x;
    *(int *)(data_ov002_022d1a18+0x30)=data_02103fcc.y;
    func_ov002_0229cf8c((int)data_ov002_022d0f34,(int)data_ov002_022d1a18,data_02103fcc.y,data_02103fcc.x);
    func_ov002_022a36b4(data_ov002_022d1320);
    func_ov002_022a5bec(data_ov002_022d1330);
    func_ov002_022afea8(data_ov002_022d1a04);
    func_ov002_022aab84(data_ov002_022d1968);
    func_ov002_022ae678(data_ov002_022d19bc);
    func_ov002_0229f46c(data_ov002_022d10dc);
    func_ov002_0229a304(0);
    if(data_02103fcc.mode==3) {
        task=func_02006bf0(func_02011b58(data_02103fcc.entry),4,0);
        func_ov002_021ae99c(task);
        Task_InvokeLocked(task);
    } else if(data_02103fcc.mode==2) func_ov002_021ae978();
    else func_ov002_021ae7bc();
    func_0208e2f4((volatile u16 *)0x04000050,0x3f,-16);
    func_0208e2f4((volatile u16 *)0x04001050,0x3f,-16);
    func_ov002_022aa67c(data_ov002_022d1330);
    func_ov002_022a567c(data_ov002_022d1320,1,0);
    data_ov002_022d0e4c.f_d8=func_ov002_02299c24();
    func_0203737c(data_ov002_022d0e4c.f_d8,1,0,-1);
    data_02103fcc.f2c=0;
    return 1;
}


