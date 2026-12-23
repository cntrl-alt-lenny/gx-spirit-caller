typedef unsigned short u16;
typedef unsigned int u32;
struct Flags { u16 bit0:1; u16 rest:15; };
struct Self { u16 id; struct Flags flags; u16 pad[2]; u16 count; };
struct F021f4a4c_F2 { u16 bit0:1; u16 fld5:5; u16 rest:10; };
struct F021f4a4c_Self { u16 pad0; struct F021f4a4c_F2 f2; };
struct Ov002Self { u16 f0; u16 b0:1; };
struct State { char pad[0x5b4]; int step; };
struct Request { char pad[0xd44]; u32 count; char pad2[0x28]; int a,b,c; };
extern struct State data_ov002_022ce1a8;
extern struct Request data_ov002_022d008c;
extern int func_ov002_021b3dec(int arg0,int arg1,int arg2);
extern int func_ov002_021f495c(struct F021f4a4c_Self *self,int unused1);
extern int func_ov002_021ca5b8(int arg0,int arg1);
extern int func_ov002_02253600(void *self,int arg1,int arg2);
extern void func_ov002_021df5e4(int arg0,int arg1);
extern void func_ov002_021ae320(int a,int b);
extern int func_ov002_021bbe70(int arg0);
extern void func_ov002_02259274(int arg0,int arg1,int arg2);
extern int func_ov002_021f6850(struct Ov002Self *self,int player,int idx);
extern int func_ov002_0225930c(void);
extern int func_ov002_021de55c(int a,int b,int c,int unused3);
extern void func_ov002_021af8f0(int player,int phase,int card,int arg);
extern u32 *func_ov002_021aff6c(int id);
extern void func_ov002_021d8038(int arg0,void *arg1,int arg2);
int func_ov002_021f68ac(struct Self *self,int arg1) {
    int found;
    u32 i;
    found=func_ov002_021b3dec(self->flags.bit0,11,0x14a0);
    if (data_ov002_022ce1a8.step==0) {
        func_ov002_021f495c((struct F021f4a4c_Self *)self,arg1);
        self->count=0;
        if (!func_ov002_021ca5b8(self->flags.bit0,self->flags.bit0)) return -1;
        if (!found) {
            if (!func_ov002_02253600(self->flags.bit0,self->id,0)) return -1;
        }
    }
    if (found) {
        switch(data_ov002_022ce1a8.step) {
        case 0:
            func_ov002_021df5e4(self->flags.bit0,0x14a0);
            func_ov002_021ae320(self->flags.bit0,0x50);
            data_ov002_022ce1a8.step++;
            return 0;
        case 1:
            if (!func_ov002_021bbe70(self->flags.bit0)) return 1;
            func_ov002_02259274(self->flags.bit0,self->id,(int)func_ov002_021f6850);
            data_ov002_022ce1a8.step++;
            return 0;
        case 2:
            if (func_ov002_0225930c()) {
                func_ov002_021de55c((int)self,data_ov002_022d008c.a,data_ov002_022d008c.b+data_ov002_022d008c.c,0);
                self->count++;
                if (self->count==3) return 1;
                data_ov002_022ce1a8.step--;
            } else {
                if (self->count!=0) return 1;
            }
            return 0;
        }
    } else {
        switch(data_ov002_022ce1a8.step) {
        case 0:
            func_ov002_021ae320(self->flags.bit0,0x56);
            data_ov002_022ce1a8.step++;
            return 0;
        case 1:
            func_ov002_021af8f0(self->flags.bit0,0x2a,self->id,0);
            data_ov002_022ce1a8.step++;
            return 0;
        case 2:
            for(i=0;i<data_ov002_022d008c.count;i++) {
                u32 *p=func_ov002_021aff6c(i+1);
                func_ov002_021d8038(self->flags.bit0,p,0);
            }
            self->count=data_ov002_022d008c.count;
            data_ov002_022ce1a8.step++;
            return 0;
        }
    }
    return 1;
}
