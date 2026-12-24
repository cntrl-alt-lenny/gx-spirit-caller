#include "game/ov002_duel.h"

struct Obj { u16 id; u16 side:1; u16 rest:15; u16 pad[2]; u16 a,b,result; };
struct State { char pad[0x5b4]; int step; };
struct Stats { int pad[5]; int a,b; int tail[4]; };
extern struct State data_ov002_022ce288;

extern int data_ov002_022cd744[];
extern void func_ov002_0226aff0(int arg0, unsigned short arg1, int arg2);
extern void Ov002_ComputeCardStats(int,int,struct Stats *);
extern int func_ov002_021ae514(int,int,int,int,int,int);
extern void func_ov002_021deb28(int a,int b);
extern void func_ov002_0226b0d0(int arg0,int arg1,int arg2);
int Ov002_StartMystikWok(struct Obj *self) {
    struct Stats stats;
    switch(data_ov002_022ce288.step) {
    case 0:
        func_ov002_0226aff0(self->side,65535,0);
        data_ov002_022ce288.step++;
        return 0;
    case 1:
        Ov002_ComputeCardStats((unsigned char)data_ov002_022cf16c.replyValues[0],(unsigned char)(data_ov002_022cf16c.replyValues[0] >> 8),&stats);
        self->a = stats.a > 65535 ? 65535 : stats.a;
        self->b = stats.b > 65535 ? 65535 : stats.b;
        if(data_ov002_022cd744[self->side] == 1) {
            data_ov002_022cf16c.dialogResult = self->a < self->b ? 1 : 0;
        } else {
            func_ov002_021ae514(129,408,409,0,0,15);
        }
        data_ov002_022ce288.step++;
        return 0;
    case 2:
        func_ov002_021deb28((unsigned char)data_ov002_022cf16c.replyValues[0],(unsigned char)(data_ov002_022cf16c.replyValues[0] >> 8));
        data_ov002_022ce288.step++;
        return 0;
    case 3:
        switch(data_ov002_022cf16c.dialogResult) {
        case 0: self->result=self->a; break;
        case 1: self->result=self->b; break;
        }
        func_ov002_0226b0d0(1-self->side,self->id,data_ov002_022cf16c.dialogResult);
        data_ov002_022ce288.step++;
        return 0;
    default: return 1;
    }
}
