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
extern Context data_ov002_022d0e4c;
extern int data_ov002_022d0f34[], data_ov002_022d1a04[];
extern Obj data_ov002_022d1320;
extern char data_ov002_022d10dc[],data_ov002_022d1330[],data_ov002_022d19bc[],data_ov002_022d1968[],data_ov002_022d1a18[],data_ov002_022d1a9c[];
extern struct S022b53c4 data_ov002_022d1a84;
extern Pair data_ov002_022d281c[];
extern State data_ov002_022d0e9c,data_ov002_022d0eb8;
extern u32 gDepthBufferW,gManualSort;
extern void func_ov002_0229a38c(void);
extern void Keys_Update(void),Touch_Update(void);
extern void func_ov002_0229d044(int *arg0);
extern void func_ov002_022a5848(Obj *p);
extern void func_ov002_022a204c(void *p);
extern void func_ov002_022b005c(void *p);
extern void func_ov002_022a85b0(void *p);
extern void func_ov002_022aebe4(void *p);
extern void func_ov002_022ab2a4(void *p);
extern void func_ov002_022b3808(void *p);
extern void func_ov002_022b52b4(struct S022b53c4 *p);
extern void func_ov002_022b584c(void *p);
extern void func_ov002_022bda34(Pair *arr);
extern int ScriptPlayer_Update(void),ScriptPlayer_Draw(void);
extern void Object3d_Update(void),Object3d_Draw(void);
extern int func_ov002_021b0950(void);
extern void func_ov002_022a8b54(int x);
extern void func_ov002_022a58b0(void *p);
extern void func_ov002_022a2e48(void *p);
extern void func_ov002_022af1c8(void *p);
extern void func_ov002_022a8b6c(void *p);
extern void func_ov002_022b0198(int *arg);
extern void func_ov002_022ab2a8(void *p);
extern void func_ov002_022b4f94(void *p);
extern void func_ov002_022b52fc(u32 *obj);
extern void func_ov002_022b7f88(void *p);
extern void func_ov002_022bda74(void *p);
extern int Sound_GetCurrentMusic(void);
int func_ov002_0229a87c(void) {
    int result, i;
    func_ov002_0229a38c();
    for (i=0; i <= (gSharedState.limit < 4 ? gSharedState.limit : 4); i++) {
        if(i>0) {
            Keys_Update();
            Touch_Update();
            gSharedState.count++;
        }
        if(data_ov002_022d0e4c.timer != 0) data_ov002_022d0e4c.timer--;
        func_ov002_0229d044(data_ov002_022d0f34);
        func_ov002_022a5848(&data_ov002_022d1320);
        func_ov002_022a204c(data_ov002_022d10dc);
        func_ov002_022b005c(data_ov002_022d1a04);
        func_ov002_022a85b0(data_ov002_022d1330);
        func_ov002_022aebe4(data_ov002_022d19bc);
        func_ov002_022ab2a4(data_ov002_022d1968);
        func_ov002_022b3808(data_ov002_022d1a18);
        func_ov002_022b52b4(&data_ov002_022d1a84);
        func_ov002_022b584c(data_ov002_022d1a9c);
        func_ov002_022bda34(data_ov002_022d281c);
        ScriptPlayer_Update();
        Object3d_Update();
        result=func_ov002_021b0950();
        if(result != 0) break;
    }
    func_ov002_022a8b54((int)data_ov002_022d1330);
    func_ov002_022a58b0(&data_ov002_022d1320);
    func_ov002_022a2e48(data_ov002_022d10dc);
    func_ov002_022af1c8(data_ov002_022d19bc);
    func_ov002_022a8b6c(data_ov002_022d1330);
    func_ov002_022b0198(data_ov002_022d1a04);
    func_ov002_022ab2a8(data_ov002_022d1968);
    func_ov002_022b4f94(data_ov002_022d1a18);
    func_ov002_022b52fc((u32 *)&data_ov002_022d1a84);
    func_ov002_022b7f88(data_ov002_022d1a9c);
    func_ov002_022bda74(data_ov002_022d281c);
    ScriptPlayer_Draw();
    Object3d_Draw();
    NNS_G2dApplyOamManagerToHW(&data_ov002_022d0e9c);
    NNS_G2dApplyOamManagerToHW(&data_ov002_022d0eb8);
    NNS_G2dResetOamManagerBuffer(&data_ov002_022d0e9c);
    NNS_G2dResetOamManagerBuffer(&data_ov002_022d0eb8);
    *(volatile u32 *)0x04000540=(gDepthBufferW << 1) | gManualSort;
    if(result) return Sound_GetCurrentMusic() < 42;
    return 0;
}

