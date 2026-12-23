typedef unsigned short u16;
struct Self { u16 f0; u16 b0:1; u16 rest:15; };
typedef struct { char pad0[2]; unsigned short bit0:1; unsigned short pad1:15; } S021ef92c;
struct State { char pad[0x5a8]; int state; int index; };
struct Command { char pad[0xd44]; int ready; char pad2[0x28]; int a; int b; int c; };
struct Row { char pad[12]; unsigned int count; char rest[0x858]; };
extern struct State data_ov002_022ce1a8;
extern struct Command data_ov002_022d008c;
extern struct Row data_ov002_022cf08c[];
extern unsigned int data_ov002_022cf098[];
extern int data_ov002_022cd664[];
extern void func_ov002_021ae320(int a, int b);
extern int func_ov002_021ae3a4(int x);
extern int func_ov002_021ca1d8(int a);
extern int func_ov002_02257790(void *self, int (*fn)());
extern int func_ov002_021de3c0(int arg0,int arg1,int arg2);
extern int func_ov002_021deaf0(int a,int b,int c);
extern int func_ov002_021e952c(void *self,int player,int idx);
extern int func_ov002_021ef83c(S021ef92c *p,int arg1,int arg2);
extern int func_ov002_022106c4(int a,int b,int c);
extern int func_ov002_022535a4(int ctx,int card_id,int arg2);
extern int func_ov002_022576f4(void *self);
extern void func_ov002_02259204(int arg0);
extern int func_ov002_022592c0(int a,int b,int c);
extern int func_ov002_0225930c(void);
extern int func_ov002_0227acc8(int side, void *p, int c, int d);
extern void func_ov002_022903f0(int a,int b,int (*c)(int,int,int));
int func_ov002_022291a0(struct Self *self) {
    unsigned int i;
    unsigned int count;
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        if (func_ov002_021ca1d8(self->b0) == 0) return 0;
        if (func_ov002_022576f4(self) == 0) return 0;
        count = *(unsigned int *)((char *)data_ov002_022cf098 + (self->b0 & 1) * 0x868);
        for (i = 0; i < count; i++) {
            if (func_ov002_022535a4(self->b0,self->f0,i) != 0) return 0x7f;
            count = data_ov002_022cf08c[self->b0 & 1].count;
        }
        return 0;
    case 0x7f:
        func_ov002_021ae320(self->b0,0x12);
        func_ov002_022592c0(self->b0,1,(int)func_ov002_021ef83c);
        return 0x7e;
    case 0x7e:
        if (func_ov002_0225930c() == 0) return 0x7f;
        func_ov002_021deaf0((int)self,data_ov002_022d008c.a,data_ov002_022d008c.b + data_ov002_022d008c.c);
        return 0x7d;
    case 0x7d:
        if (data_ov002_022cd664[self->b0] == 1) {
            func_ov002_022903f0(self->b0,self->f0,func_ov002_022106c4);
        } else {
            func_ov002_021ae320(self->b0,0x11e);
            func_ov002_02259204((int)func_ov002_022106c4);
        }
        return 0x7c;
    case 0x7c:
        if (func_ov002_0225930c() == 0) return 0x7d;
        data_ov002_022ce1a8.index = data_ov002_022d008c.c;
        return 0x7b;
    case 0x7b:
        func_ov002_0227acc8(self->b0,(char *)&data_ov002_022cf08c[self->b0 & 1] + 0x120 + data_ov002_022ce1a8.index * 4,1,self->f0 << 16);
        return 0x7a;
    case 0x7a:
        if (func_ov002_02257790(self,func_ov002_021e952c) == 0) return 0;
        if (data_ov002_022cd664[self->b0] == 1) data_ov002_022d008c.ready = 1;
        else func_ov002_021ae3a4(0x68);
        return 0x79;
    case 0x79:
        if (data_ov002_022d008c.ready == 0) return 0;
        func_ov002_022592c0(self->b0,self->f0,(int)func_ov002_021e952c);
        return 0x78;
    case 0x78:
        if (func_ov002_0225930c() == 0) return 0x7a;
        func_ov002_021de3c0((int)self,data_ov002_022d008c.a,data_ov002_022d008c.b + data_ov002_022d008c.c);
        return 0;
    default: return 0;
    }
}


