typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;
typedef struct { u16 id; u16 side:1; u16 pad:11; u16 mode:2; u16 pad2:2; u16 f4,f6,count,limit; } Self;
struct Ov002Self { u16 f0; u16 b0:1; };
typedef Self Self02203b8c;
struct State { char pad[0x5b4]; int step; int f5b8; u32 index; };
struct Request { char pad[0xd44]; u32 count; char pad2[0x28]; int a,b,c; };
struct Slot { u32 id:13; u32 rest:19; char pad[16]; };
extern struct State data_ov002_022ce288;
extern struct Request data_ov002_022d016c;
extern int data_ov002_022cd744[];
struct Player { char pad[0x30]; struct Slot cards[5]; char tail[2004]; };
extern struct Player data_ov002_022cf16c[];
extern void func_ov002_021ae400(int a,int b);
extern int func_ov002_021ae484(int x);
extern void func_ov002_021af9d0(int player,int phase,int card,int arg);
extern int *func_ov002_021afb74(void);
extern void func_ov002_021afffc(s32 id);
extern int func_ov002_021b3ecc(int arg0,int arg1,int arg2);
extern int func_ov002_021bbf50(int arg0);
extern int func_ov002_021c325c(int self);
/* This caller supplies only two arguments to the four-argument thunk. */
extern int func_ov002_021c84e0();
extern void func_ov002_021d8128(int arg0,void *arg1,int arg2);
extern int func_ov002_021de64c(int a,int b,int c,int unused3);
extern int func_ov002_021f6940(struct Ov002Self *self,int player,int idx);
/* This caller forwards r1 unchanged. The current callee definition only names self. */
extern int func_ov002_02203b8c(Self02203b8c *self, int arg1);
extern int func_ov002_022577dc(void *self);
extern int func_ov002_02257ab8(int a,int b);
extern void func_ov002_0225935c(int arg0,int arg1,int arg2);
extern int func_ov002_022593f4(void);
extern int func_ov002_02280714(int arg0,int arg1,int arg2,int limit);
int func_ov002_021f6c60(Self *self, int arg1) {
    int limit, n;
    int low,high;
    int p,s,found;
    u32 id;
    switch (data_ov002_022ce288.step) {
    case 0:
        if (self->mode==3) {
            data_ov002_022d016c.count=1;
        } else if (func_ov002_02203b8c(self, arg1)==2) {
            if (data_ov002_022cd744[self->side]==1) data_ov002_022d016c.count=1;
            else func_ov002_021ae484(0x10e);
        } else data_ov002_022d016c.count=0;
        data_ov002_022ce288.step++;
        return 0;
    case 1:
        self->count=data_ov002_022d016c.count;
        if (data_ov002_022d016c.count==0) return 1;
        data_ov002_022ce288.step++;
        return 0;
    }
    if (func_ov002_021b3ecc(self->side,11,0x14a0)==0) {
        switch(data_ov002_022ce288.step) {
        case 2:
            if(data_ov002_022cd744[self->side]==1) {
                if(func_ov002_021c325c(self->side)>12) n=12;
                else n=func_ov002_021c325c(self->side);
                for(limit=n;limit>0;limit--) {
                    self->limit=limit;
                    if(func_ov002_02257ab8((int)self,1-self->side)!=0) break;
                }
                if(limit==0) {
                    for(limit=1;limit<=n;limit++) {
                        self->limit=limit;
                        if(func_ov002_02257ab8((int)self,self->side)!=0) break;
                    }
                }
                func_ov002_02280714(self->side,self->id,0,limit);
                data_ov002_022ce288.step=5;
                data_ov002_022ce288.index=0;
                return 0;
            }
            func_ov002_021ae400(self->side,0xa4);
            data_ov002_022ce288.step++;
            return 0;
        case 3:
            func_ov002_021af9d0(self->side,0x33,self->id,0);
            data_ov002_022ce288.step++;
            return 0;
        case 4:
            self->limit=data_ov002_022d016c.count;
            if(func_ov002_022577dc(self)==0) {
                data_ov002_022ce288.step--;
                return 0;
            }
            data_ov002_022ce288.step++;
            data_ov002_022ce288.index=0;
            return 0;
        case 5:
            if(data_ov002_022ce288.index<data_ov002_022d016c.count) {
                func_ov002_021afffc(data_ov002_022ce288.index+1);
                func_ov002_021d8128(self->side,func_ov002_021afb74(),0);
                data_ov002_022ce288.index++;
                return 0;
            }
            break;
        }
    } else {
        switch(data_ov002_022ce288.step) {
        case 2:
            func_ov002_021ae400(self->side,0xa4);
            data_ov002_022ce288.step++;
            data_ov002_022ce288.index=0;
            return 0;
        case 3:
            if(func_ov002_021bbf50(self->side)==0) {
                data_ov002_022ce288.step=5;
                return 0;
            }
            low=data_ov002_022ce288.index;
            high=low+func_ov002_021bbf50(self->side);
            found=0;
            for(p=0;p<2;p++) {
                struct Slot *slot=data_ov002_022cf16c[p & 1].cards;
                for(s=0;s<5;s++,slot++) {
                    id=slot->id;
                    int value=func_ov002_021c84e0(p,s);
                    if(id!=0 && value>low && value<=high) {
                        found=1;
                        break;
                    }
                }
            }
            if(found==0) {
                data_ov002_022ce288.step=5;
                return 0;
            }
            func_ov002_0225935c(self->side,self->id,(int)func_ov002_021f6940);
            data_ov002_022ce288.step++;
            return 0;
        case 4:
            if(func_ov002_022593f4()!=0) {
                func_ov002_021de64c((int)self,data_ov002_022d016c.a,data_ov002_022d016c.b+data_ov002_022d016c.c,0);
                data_ov002_022ce288.index++;
                data_ov002_022ce288.step--;
            } else {
                if(data_ov002_022ce288.index==0) data_ov002_022ce288.step=0;
                else {
                    self->limit=data_ov002_022ce288.index;
                    if(func_ov002_022577dc(self)!=0) data_ov002_022ce288.step++;
                }
            }
            return 0;
        case 5:
            self->limit=data_ov002_022ce288.index;
            data_ov002_022ce288.step++;
            return 0;
        }
    }
    return 1;
}
