#include <nitro/mi.h>

typedef unsigned short u16;
typedef int fx32;
typedef struct { char pad[0xd0]; int f_d0, f_d4, f_d8; } State;
typedef struct { char pad[0x2c]; int f2c; char gap[0xb58]; int mode, entry; char gap2[0x2c]; int x, y; } Duel;
typedef struct { int a,b; } Pair_ov002_022bdb18;
typedef struct { Pair_ov002_022bdb18 pairs[16]; int last; } T_ov002_022bdb18;
extern State data_ov002_022d0f2c;
extern Duel data_021040ac;
extern char data_02104ce4[], data_ov002_022cd73c[];
extern int data_ov002_022d1b64;
extern char data_ov002_022d1b7c[], data_ov002_022d1af8[], data_ov002_022d1014[];
extern T_ov002_022bdb18 data_ov002_022d28fc;
extern int data_ov002_022d1400[];
extern char data_ov002_022d1410[],data_ov002_022d1ae4[],data_ov002_022d1a48[],data_ov002_022d1a9c[],data_ov002_022d11bc[];
extern void func_ov002_022b52c4(int *p);
extern void func_ov002_022b5590(void *p);
extern void func_ov002_022bdb18(T_ov002_022bdb18 *p);
extern void func_ov002_022b2fbc(char *o);
extern int func_ov002_0229d09c(int a,int unused1,int unused2,int d);
extern void func_ov002_022a37c4(int *p);
extern void func_ov002_022a5d28(void *p);
extern void func_ov002_022affe4(void *arg0);
extern void func_ov002_022aacc0(void *p);
extern void func_ov002_022ae7b4(void *p);
extern void func_ov002_0229f57c(void *p);
extern void func_ov002_0229a414(int flag);
extern int func_02011b8c(int idx);
extern void *func_02006c0c(int entry,int a,int b);
extern int func_ov002_021aea7c(void *p);
extern void Task_InvokeLocked(void *p);
extern int func_ov002_021aea58(void);
extern int func_ov002_021ae89c(void);
extern void func_0208e2f4(u16 *ptr,fx32 a,fx32 brightness);
extern void func_ov002_022aa7b8(void *p);
extern void func_ov002_022a57b8(void *p,int a,int b);
extern int func_ov002_02299d34(void);
extern int func_020373cc(int a,int b,int c,int d);
int func_ov002_0229a7e8(void) {
    void *task;
    Copy32(data_02104ce4,data_ov002_022cd73c,0x22c);
    data_ov002_022d0f2c.f_d0=0;
    data_ov002_022d0f2c.f_d4 = data_ov002_022d0f2c.f_d4 < 4 ? 4 : data_ov002_022d0f2c.f_d4;
    func_ov002_022b52c4(&data_ov002_022d1b64);
    func_ov002_022b5590(data_ov002_022d1b7c);
    func_ov002_022bdb18(&data_ov002_022d28fc);
    func_ov002_022b2fbc(data_ov002_022d1af8);
    *(int *)(data_ov002_022d1af8+0x2c)=data_021040ac.x;
    *(int *)(data_ov002_022d1af8+0x30)=data_021040ac.y;
    func_ov002_0229d09c((int)data_ov002_022d1014,(int)data_ov002_022d1af8,data_021040ac.y,data_021040ac.x);
    func_ov002_022a37c4(data_ov002_022d1400);
    func_ov002_022a5d28(data_ov002_022d1410);
    func_ov002_022affe4(data_ov002_022d1ae4);
    func_ov002_022aacc0(data_ov002_022d1a48);
    func_ov002_022ae7b4(data_ov002_022d1a9c);
    func_ov002_0229f57c(data_ov002_022d11bc);
    func_ov002_0229a414(0);
    if(data_021040ac.mode==3) {
        task=func_02006c0c(func_02011b8c(data_021040ac.entry),4,0);
        func_ov002_021aea7c(task);
        Task_InvokeLocked(task);
    } else if(data_021040ac.mode==2) func_ov002_021aea58();
    else func_ov002_021ae89c();
    func_0208e2f4((volatile u16 *)0x04000050,0x3f,-16);
    func_0208e2f4((volatile u16 *)0x04001050,0x3f,-16);
    func_ov002_022aa7b8(data_ov002_022d1410);
    func_ov002_022a57b8(data_ov002_022d1400,1,0);
    data_ov002_022d0f2c.f_d8=func_ov002_02299d34();
    func_020373cc(data_ov002_022d0f2c.f_d8,1,0,-1);
    data_021040ac.f2c=0;
    return 1;
}


