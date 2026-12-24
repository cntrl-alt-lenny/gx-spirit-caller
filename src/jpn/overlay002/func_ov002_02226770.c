typedef unsigned short u16;
typedef unsigned char u8;
struct Input { u16 code; u16 side:1; u16 rest:15; };
struct State { char pad[0x5a8]; int state; int count; };
struct Command { unsigned id:13; unsigned side:1; unsigned rest:18; };
typedef struct { u16 f0; u16 flag0:1; u16 field:5; u16 rest:10; } Card021c1e44;
struct node;
struct Node;
extern struct State data_ov002_022ce1a8;
extern u8 data_ov002_022cf0c4[];
extern unsigned int func_0202b824(int id);
extern unsigned int func_0202b83c(int id);
extern unsigned int func_0202b854(int id);
extern int func_ov002_021bc538(int);
extern int func_ov002_021bc5e4(int);
extern int func_ov002_021c1d64(Card021c1e44 *,int,int);
extern int func_ov002_021ca1d8(int a);
extern int func_ov002_021ca310(int,int);
extern int func_ov002_021b9dec(int,int);
extern void func_ov002_021c4bbc(int,int,int *);
extern void func_ov002_021d58dc(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
extern u16 func_ov002_0223dda4(struct node *,int);
extern int func_ov002_0223de48(struct Node *,int,int *);
extern void func_ov002_0227acc8(int side, void *p, int c, int d);
int func_ov002_02226770(struct Input *self) {
    int pair, side, slot;

    int info[11];
    int a,b,c;
    int value;
    switch(data_ov002_022ce1a8.state) {
    case 0x80:
        if (!func_ov002_021bc538(self->side)) return 0;
        if (!func_ov002_021ca1d8(self->side)) return 0;
        if (func_ov002_0223de48((struct Node *)self,0,0)) {
            pair = func_ov002_0223dda4((struct node *)self,0);
            side = (u8)pair;
            slot = (u8)((u16)pair >> 8);
            if (*(u16 *)(data_ov002_022cf0c4 + (side & 1)*0x868 + slot*20) != 0) {
                if (!func_ov002_021c1d64((Card021c1e44 *)self,side,slot)) {
                    if (func_ov002_021ca310(self->side,func_ov002_021b9dec(side,slot))) {
                        struct Command cmd = {0};
                        cmd.id = 0x1602;
                        cmd.side = self->side;
                        data_ov002_022ce1a8.count = func_ov002_021bc5e4(self->side);
                        func_ov002_0227acc8(self->side,&cmd,1,(self->code << 16) | 1);
                        return 0x7f;
                    }
                }
            }
        }
        break;
    case 0x7f:
        pair = func_ov002_0223dda4((struct node *)self,0);
        side = (u8)pair;
        slot = (u8)((u16)pair >> 8);
        func_ov002_021c4bbc(side,slot,info);
        a = func_0202b824(info[0]);
        b = func_0202b83c(info[0]);
        c = func_0202b854(info[0]);
        func_ov002_021d58dc(self->side,data_ov002_022ce1a8.count,0x1602,5,(u16)((u8)((b & 15) | ((u8)(c & 15)<<4)) | ((u8)a << 8)));
        value = info[7];
        if (value > 0xffff) value = 0xffff;
        func_ov002_021d58dc(self->side,data_ov002_022ce1a8.count,0x1602,5,(u16)value);
        value = info[8];
        if (value > 0xffff) value = 0xffff;
        func_ov002_021d58dc(self->side,data_ov002_022ce1a8.count,0x1602,5,(u16)value);
        func_ov002_021d58dc(side,slot,(u16)((u8)self->side | ((u8)data_ov002_022ce1a8.count << 8)),7,0);
        break;
    }
    return 0;
}


