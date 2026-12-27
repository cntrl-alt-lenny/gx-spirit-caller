#include "../game/ov002_duel.h"

struct Obj { u16 id; u16 side:1; u16 rest:15; u16 pad[2]; u16 a,b,result; };
struct State { char pad[0x5b4]; int step; };
struct Stats { int pad[5]; int a,b; int tail[4]; };
extern struct State data_ov002_022ce1a8;

extern int data_ov002_022cd664[];
extern void Ov002_RequestTributeChoice(int player, unsigned short excludedLocation, int options);
extern void Ov002_ComputeCardStats(int player,int slot,struct Stats *ctx);
extern int Ov002_AskFromFourOptions(int text,int first,int second,int third,int fourth,int flags);
extern void func_ov002_021dea38(int a,int b);
extern void Ov002_RequestShowSelection(int player,int effectId,int selection);
int Ov002_StartMystikWok(struct Obj *self) {
    struct Stats stats;
    switch(data_ov002_022ce1a8.step) {
    case 0:
        Ov002_RequestTributeChoice(self->side,65535,0);
        data_ov002_022ce1a8.step++;
        return 0;
    case 1:
        Ov002_ComputeCardStats((unsigned char)data_ov002_022cf08c.replyValues[0],(unsigned char)(data_ov002_022cf08c.replyValues[0] >> 8),&stats);
        self->a = stats.a > 65535 ? 65535 : stats.a;
        self->b = stats.b > 65535 ? 65535 : stats.b;
        if(data_ov002_022cd664[self->side] == 1) {
            data_ov002_022cf08c.dialogResult = self->a < self->b ? 1 : 0;
        } else {
            Ov002_AskFromFourOptions(129,408,409,0,0,15);
        }
        data_ov002_022ce1a8.step++;
        return 0;
    case 2:
        func_ov002_021dea38((unsigned char)data_ov002_022cf08c.replyValues[0],(unsigned char)(data_ov002_022cf08c.replyValues[0] >> 8));
        data_ov002_022ce1a8.step++;
        return 0;
    case 3:
        switch(data_ov002_022cf08c.dialogResult) {
        case 0: self->result=self->a; break;
        case 1: self->result=self->b; break;
        }
        Ov002_RequestShowSelection(1-self->side,self->id,data_ov002_022cf08c.dialogResult);
        data_ov002_022ce1a8.step++;
        return 0;
    default: return 1;
    }
}
