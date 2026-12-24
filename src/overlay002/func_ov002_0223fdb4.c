#include "game/ov002_duel.h"

struct Self { u16 id; u16 side:1; u16 slot:5; u16 rest:10; u16 f4; union {u16 raw; struct {u16 low:8; u16 high:8;} b;} f6; };
struct State { char pad[0x5b8]; int step; };
extern struct State data_ov002_022ce288;

extern int func_ov002_0223fd74(void *arg0,int arg1,int arg2);
extern int Ov002_CountFittingSlots(void *self);
extern void func_ov002_021ae400(int a,int b);
extern void Ov002_AddTarget(struct Self *self,int side,int slot);
extern void Ov002_StartSlotSelection(int arg0,int arg1,int arg2);
extern void func_ov002_022593a8(int a,int b,int c);
extern int Ov002_IsTargetPicked(void);
extern void func_ov002_0229cd88(void *self,unsigned int arg1);
extern void func_ov002_0229cf10(char *dst,const char *fmt,int val);
int func_ov002_0223fdb4(struct Self *self) {
    char buf[256];
    int count=2;
    if(self->id==0x18f8) count=data_ov002_022cf16c.players[self->side & 1].slots[self->slot].counter;
    switch(data_ov002_022ce288.step) {
    case 0:
        if(Ov002_CountFittingSlots(self)<count) return 1;
        data_ov002_022ce288.step++;
        return 0;
    case 1:
        switch(self->id) {
        case 0x1147: func_ov002_0229cd88(buf,0x69); break;
        case 0x11f0: case 0x18f8: func_ov002_0229cf10(buf,(const char *)0x71,count); break;
        case 0x184a: func_ov002_0229cf10(buf,(const char *)0x116,count); break;
        case 0x17ea: func_ov002_0229cf10(buf,(const char *)0x6d,count); break;
        case 0x1a35: func_ov002_0229cd88(buf,0x119); break;
        }
        func_ov002_021ae400(self->side,(int)buf);
        Ov002_StartSlotSelection(self->side,self->id,(int)func_ov002_0223fd74);
        data_ov002_022ce288.step++;
        return 0;
    case 3:
        func_ov002_022593a8(self->side,self->id,(int)func_ov002_0223fd74);
        data_ov002_022ce288.step++;
        return 0;
    case 2: case 4:
        if(Ov002_IsTargetPicked()) {
            Ov002_AddTarget(self,data_ov002_022cf16c.selectedPlayer,data_ov002_022cf16c.selectedArea+data_ov002_022cf16c.selectedIndex);
            if(count<=self->f6.b.low) return 1;
            data_ov002_022ce288.step=3;
            return 0;
        }
        data_ov002_022ce288.step--;
        return 0;
    }
    return 1;
}
