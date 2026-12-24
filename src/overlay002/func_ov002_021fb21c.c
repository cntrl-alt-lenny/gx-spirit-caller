#include "game/ov002_duel.h"

typedef struct { u16 w0; u16 bit0:1; u16 index:5; u16 pad1:8; u16 bit14:1; u16 pad15:1; u16 low:6; u16 id:9; u16 rest:1; u16 pad[3]; u16 result; } S021ff3bc;

extern struct { char pad[0x5b4]; int step; } data_ov002_022ce288;
extern int data_ov002_022cd744[];
extern int func_ov002_021ea1b4(S021ff3bc *, int, int);
extern int Ov002_CountSlotsWhere(void *self, int (*fn)());
extern int func_ov002_021ff3bc(S021ff3bc *p, int unused1);
extern int func_ov002_021ca3f0(int arg0, int arg1);
extern int func_ov002_021f4260(int, int);
extern int func_ov002_021ae514(int, int, int, int, int, int);
extern void func_ov002_0226b0d0(int arg0, int arg1, int arg2);
int func_ov002_021fb21c(S021ff3bc *self, int arg1) {
    int flags;
    int a,b,c;
    Ov002Player *table;
    switch(data_ov002_022ce288.step) {
    case 0:
        flags=0;
        table=&data_ov002_022cf16c.players[self->bit0 & 1];
        if(table->slots[self->index].card.index*2+table->slots[self->index].card.player==self->id) flags|=1;
        if(Ov002_CountSlotsWhere(self,func_ov002_021ea1b4)) flags|=2;
        table=&data_ov002_022cf16c.players[self->bit0 & 1];
        if(table->slots[self->index].card.index*2+table->slots[self->index].card.player==self->id && func_ov002_021ff3bc(self,arg1)) {
            if(func_ov002_021ca3f0(self->bit0,0x19ed)) flags|=4;
        }
        if(data_ov002_022cd744[self->bit0]==1) {
            if(flags & 4) data_ov002_022cf16c.dialogResult=2;
            else if(flags & 2) data_ov002_022cf16c.dialogResult=1;
            else data_ov002_022cf16c.dialogResult=0;
        } else {
            a=func_ov002_021f4260(self->w0,0);
            b=func_ov002_021f4260(self->w0,1);
            c=func_ov002_021f4260(self->w0,2);
            func_ov002_021ae514(0x103,a,b,c,0,flags);
        }
        data_ov002_022ce288.step++;
        return 0;
    case 1:
        self->result=data_ov002_022cf16c.dialogResult+1;
        func_ov002_0226b0d0(1-self->bit0,self->w0,data_ov002_022cf16c.dialogResult);
        data_ov002_022ce288.step++;
        return 0;
    case 2: return 1;
    }
    return 0;
}
