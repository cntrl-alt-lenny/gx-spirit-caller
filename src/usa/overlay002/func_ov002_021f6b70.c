typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;
typedef struct { u16 id; u16 side:1; u16 pad:11; u16 mode:2; u16 pad2:2; u16 f4,f6,count,limit; } Self;
struct Ov002Self { u16 f0; u16 b0:1; };
typedef Self Self02203b8c;
struct State { char pad[0x5b4]; int step; int f5b8; u32 index; };
struct Request { char pad[0xd44]; u32 count; char pad2[0x28]; int a,b,c; };
struct Slot { u32 id:13; u32 rest:19; char pad[16]; };
extern struct State data_ov002_022ce1a8;
extern struct Request data_ov002_022d008c;
extern int data_ov002_022cd664[];
struct Player { char pad[0x30]; struct Slot cards[5]; char tail[2004]; };
extern struct Player data_ov002_022cf08c[];
extern void func_ov002_021ae320(int a,int b);
extern int func_ov002_021ae3a4(int x);
extern void func_ov002_021af8f0(int player,int phase,int card,int arg);
extern int *func_ov002_021afa94(void);
extern void func_ov002_021aff1c(s32 id);
extern int func_ov002_021b3dec(int arg0,int arg1,int arg2);
extern int func_ov002_021bbe70(int arg0);
extern int func_ov002_021c317c(int self);
extern int func_ov002_021c8400(int player, int slot);
extern void func_ov002_021d8038(int arg0,void *arg1,int arg2);
extern int func_ov002_021de55c(int a,int b,int c,int unused3);
extern int func_ov002_021f6850(struct Ov002Self *self,int player,int idx);
/* This caller forwards r1 unchanged. The current callee definition only names self. */
extern int func_ov002_02203a9c(Self02203b8c *self, int arg1);
extern int func_ov002_022576f4(void *self);
extern int func_ov002_022579d0(int a,int b);
extern void func_ov002_02259274(int arg0,int arg1,int arg2);
extern int func_ov002_0225930c(void);
extern int func_ov002_02280604(int arg0,int arg1,int arg2,int limit);
int func_ov002_021f6b70(Self *self, int arg1) {
    int limit, n;
    int low,high;
    int p,s,found;
    u32 id;
    switch (data_ov002_022ce1a8.step) {
    case 0:
        if (self->mode==3) {
            data_ov002_022d008c.count=1;
        } else if (func_ov002_02203a9c(self, arg1)==2) {
            if (data_ov002_022cd664[self->side]==1) data_ov002_022d008c.count=1;
            else func_ov002_021ae3a4(0x10e);
        } else data_ov002_022d008c.count=0;
        data_ov002_022ce1a8.step++;
        return 0;
    case 1:
        self->count=data_ov002_022d008c.count;
        if (data_ov002_022d008c.count==0) return 1;
        data_ov002_022ce1a8.step++;
        return 0;
    }
    if (func_ov002_021b3dec(self->side,11,0x14a0)==0) {
        switch(data_ov002_022ce1a8.step) {
        case 2:
            if(data_ov002_022cd664[self->side]==1) {
                if(func_ov002_021c317c(self->side)>12) n=12;
                else n=func_ov002_021c317c(self->side);
                for(limit=n;limit>0;limit--) {
                    self->limit=limit;
                    if(func_ov002_022579d0((int)self,1-self->side)!=0) break;
                }
                if(limit==0) {
                    for(limit=1;limit<=n;limit++) {
                        self->limit=limit;
                        if(func_ov002_022579d0((int)self,self->side)!=0) break;
                    }
                }
                func_ov002_02280604(self->side,self->id,0,limit);
                data_ov002_022ce1a8.step=5;
                data_ov002_022ce1a8.index=0;
                return 0;
            }
            func_ov002_021ae320(self->side,0xa4);
            data_ov002_022ce1a8.step++;
            return 0;
        case 3:
            func_ov002_021af8f0(self->side,0x33,self->id,0);
            data_ov002_022ce1a8.step++;
            return 0;
        case 4:
            self->limit=data_ov002_022d008c.count;
            if(func_ov002_022576f4(self)==0) {
                data_ov002_022ce1a8.step--;
                return 0;
            }
            data_ov002_022ce1a8.step++;
            data_ov002_022ce1a8.index=0;
            return 0;
        case 5:
            if(data_ov002_022ce1a8.index<data_ov002_022d008c.count) {
                func_ov002_021aff1c(data_ov002_022ce1a8.index+1);
                func_ov002_021d8038(self->side,func_ov002_021afa94(),0);
                data_ov002_022ce1a8.index++;
                return 0;
            }
            break;
        }
    } else {
        switch(data_ov002_022ce1a8.step) {
        case 2:
            func_ov002_021ae320(self->side,0xa4);
            data_ov002_022ce1a8.step++;
            data_ov002_022ce1a8.index=0;
            return 0;
        case 3:
            if(func_ov002_021bbe70(self->side)==0) {
                data_ov002_022ce1a8.step=5;
                return 0;
            }
            low=data_ov002_022ce1a8.index;
            high=low+func_ov002_021bbe70(self->side);
            found=0;
            for(p=0;p<2;p++) {
                struct Slot *slot=data_ov002_022cf08c[p & 1].cards;
                for(s=0;s<5;s++,slot++) {
                    id=slot->id;
                    int value=func_ov002_021c8400(p,s);
                    if(id!=0 && value>low && value<=high) {
                        found=1;
                        break;
                    }
                }
            }
            if(found==0) {
                data_ov002_022ce1a8.step=5;
                return 0;
            }
            func_ov002_02259274(self->side,self->id,(int)func_ov002_021f6850);
            data_ov002_022ce1a8.step++;
            return 0;
        case 4:
            if(func_ov002_0225930c()!=0) {
                func_ov002_021de55c((int)self,data_ov002_022d008c.a,data_ov002_022d008c.b+data_ov002_022d008c.c,0);
                data_ov002_022ce1a8.index++;
                data_ov002_022ce1a8.step--;
            } else {
                if(data_ov002_022ce1a8.index==0) data_ov002_022ce1a8.step=0;
                else {
                    self->limit=data_ov002_022ce1a8.index;
                    if(func_ov002_022576f4(self)!=0) data_ov002_022ce1a8.step++;
                }
            }
            return 0;
        case 5:
            self->limit=data_ov002_022ce1a8.index;
            data_ov002_022ce1a8.step++;
            return 0;
        }
    }
    return 1;
}
