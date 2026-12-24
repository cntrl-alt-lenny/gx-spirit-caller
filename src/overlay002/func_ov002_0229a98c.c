#include <nnsys/g2d.h>

typedef unsigned int u32;
typedef unsigned short u16;
typedef struct { int index; u16 first,last,previous,other,pad0c,saved; int pad10,active; } State;
typedef struct { int state,pad,count; } Obj;
struct S022b53c4 { int f0; };
typedef struct { int field0,field4; } Pair;
typedef struct { char pad[0x30]; int limit; int gap; int count; } Duel;
typedef struct { char pad[0xd4]; int timer; } Context;
extern Duel gSharedState;
extern Context data_ov002_022d0f2c;
extern int data_ov002_022d1014[], data_ov002_022d1ae4[];
extern Obj data_ov002_022d1400;
extern char data_ov002_022d11bc[],data_ov002_022d1410[],data_ov002_022d1a9c[],data_ov002_022d1a48[],data_ov002_022d1af8[],data_ov002_022d1b7c[];
extern struct S022b53c4 data_ov002_022d1b64;
extern Pair data_ov002_022d28fc[];
extern State data_ov002_022d0f7c,data_ov002_022d0f98;
extern u32 gDepthBufferW,gManualSort;
extern void func_ov002_0229a49c(void);
extern void Keys_Update(void),Touch_Update(void);
extern void func_ov002_0229d154(int *arg0);
extern void func_ov002_022a5984(Obj *p);
extern void func_ov002_022a215c(void *p);
extern void func_ov002_022b0198(void *p);
extern void func_ov002_022a86ec(void *p);
extern void func_ov002_022aed20(void *p);
extern void func_ov002_022ab3e0(void *p);
extern void func_ov002_022b394c(void *p);
extern void func_ov002_022b53c4(struct S022b53c4 *p);
extern void func_ov002_022b595c(void *p);
extern void func_ov002_022bdb44(Pair *arr);
extern int ScriptPlayer_Update(void),ScriptPlayer_Draw(void);
extern void Object3d_Update(void),Object3d_Draw(void);
extern int func_ov002_021b0a30(void);
extern void func_ov002_022a8c90(int x);
extern void func_ov002_022a59ec(void *p);
extern void func_ov002_022a2f58(void *p);
extern void func_ov002_022af304(void *p);
extern void func_ov002_022a8ca8(void *p);
extern void func_ov002_022b02d4(int *arg);
extern void func_ov002_022ab3e4(void *p);
extern void func_ov002_022b50a4(void *p);
extern void func_ov002_022b540c(u32 *obj);
extern void func_ov002_022b8098(void *p);
extern void func_ov002_022bdb84(void *p);
extern int Sound_GetCurrentMusic(void);
int func_ov002_0229a98c(void) {
    int result, i;
    func_ov002_0229a49c();
    for (i=0; i <= (gSharedState.limit < 4 ? gSharedState.limit : 4); i++) {
        if(i>0) {
            Keys_Update();
            Touch_Update();
            gSharedState.count++;
        }
        if(data_ov002_022d0f2c.timer != 0) data_ov002_022d0f2c.timer--;
        func_ov002_0229d154(data_ov002_022d1014);
        func_ov002_022a5984(&data_ov002_022d1400);
        func_ov002_022a215c(data_ov002_022d11bc);
        func_ov002_022b0198(data_ov002_022d1ae4);
        func_ov002_022a86ec(data_ov002_022d1410);
        func_ov002_022aed20(data_ov002_022d1a9c);
        func_ov002_022ab3e0(data_ov002_022d1a48);
        func_ov002_022b394c(data_ov002_022d1af8);
        func_ov002_022b53c4(&data_ov002_022d1b64);
        func_ov002_022b595c(data_ov002_022d1b7c);
        func_ov002_022bdb44(data_ov002_022d28fc);
        ScriptPlayer_Update();
        Object3d_Update();
        result=func_ov002_021b0a30();
        if(result != 0) break;
    }
    func_ov002_022a8c90((int)data_ov002_022d1410);
    func_ov002_022a59ec(&data_ov002_022d1400);
    func_ov002_022a2f58(data_ov002_022d11bc);
    func_ov002_022af304(data_ov002_022d1a9c);
    func_ov002_022a8ca8(data_ov002_022d1410);
    func_ov002_022b02d4(data_ov002_022d1ae4);
    func_ov002_022ab3e4(data_ov002_022d1a48);
    func_ov002_022b50a4(data_ov002_022d1af8);
    func_ov002_022b540c((u32 *)&data_ov002_022d1b64);
    func_ov002_022b8098(data_ov002_022d1b7c);
    func_ov002_022bdb84(data_ov002_022d28fc);
    ScriptPlayer_Draw();
    Object3d_Draw();
    NNS_G2dApplyOamManagerToHW(&data_ov002_022d0f7c);
    NNS_G2dApplyOamManagerToHW(&data_ov002_022d0f98);
    NNS_G2dResetOamManagerBuffer(&data_ov002_022d0f7c);
    NNS_G2dResetOamManagerBuffer(&data_ov002_022d0f98);
    *(volatile u32 *)0x04000540=(gDepthBufferW << 1) | gManualSort;
    if(result) return Sound_GetCurrentMusic() < 42;
    return 0;
}

