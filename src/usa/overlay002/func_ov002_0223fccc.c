#include "../game/ov002_duel.h"

struct Self { u16 id; u16 side:1; u16 slot:5; u16 rest:10; u16 f4; union {u16 raw; struct {u16 low:8; u16 high:8;} b;} f6; };
struct State { char pad[0x5b8]; int step; };
extern struct State data_ov002_022ce1a8;

extern int func_ov002_0223fc8c(void *arg0,int arg1,int arg2);
extern int Ov002_CountFittingSlots(void *self);
extern void func_ov002_021ae320(int a,int b);
extern void Ov002_AddTarget(struct Self *self,int side,int slot);
extern void Ov002_StartSlotSelection(int arg0,int arg1,int arg2);
extern void func_ov002_022592c0(int a,int b,int c);
extern int Ov002_IsTargetPicked(void);
extern void func_ov002_0229cc78(void *self,unsigned int arg1);
extern void func_ov002_0229ce00(char *dst,const char *fmt,int val);
int func_ov002_0223fccc(struct Self *self) {
    char buf[256];
    int count=2;
    if(self->id==0x18f8) count=data_ov002_022cf08c.players[self->side & 1].slots[self->slot].counter;
    switch(data_ov002_022ce1a8.step) {
    case 0:
        if(Ov002_CountFittingSlots(self)<count) return 1;
        data_ov002_022ce1a8.step++;
        return 0;
    case 1:
        switch(self->id) {
        case 0x1147: func_ov002_0229cc78(buf,0x69); break;
        case 0x11f0: case 0x18f8: func_ov002_0229ce00(buf,(const char *)0x71,count); break;
        case 0x184a: func_ov002_0229ce00(buf,(const char *)0x116,count); break;
        case 0x17ea: func_ov002_0229ce00(buf,(const char *)0x6d,count); break;
        case 0x1a35: func_ov002_0229cc78(buf,0x119); break;
        }
        func_ov002_021ae320(self->side,(int)buf);
        Ov002_StartSlotSelection(self->side,self->id,(int)func_ov002_0223fc8c);
        data_ov002_022ce1a8.step++;
        return 0;
    case 3:
        func_ov002_022592c0(self->side,self->id,(int)func_ov002_0223fc8c);
        data_ov002_022ce1a8.step++;
        return 0;
    case 2: case 4:
        if(Ov002_IsTargetPicked()) {
            Ov002_AddTarget(self,data_ov002_022cf08c.selectedPlayer,data_ov002_022cf08c.selectedArea+data_ov002_022cf08c.selectedIndex);
            if(count<=self->f6.b.low) return 1;
            data_ov002_022ce1a8.step=3;
            return 0;
        }
        data_ov002_022ce1a8.step--;
        return 0;
    }
    return 1;
}
