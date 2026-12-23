typedef unsigned short u16;
typedef unsigned char u8;
struct Input { u16 code; u16 side:1; u16 pad:11; u16 mode:2; u16 rest:2; char gap[16]; unsigned flags; };
struct Row { unsigned id:13; unsigned side:1; unsigned pad:8; unsigned field:8; unsigned rest:2; char tail[16]; };
struct Entry { u16 id:13; u16 rest:3; u16 other; };
struct State { char pad[0x5a8]; int state; int count; };
struct node;
struct Node;
extern char data_ov002_022cf08c[];
extern char data_ov002_022cf0c2[];
extern int data_ov002_022cf0cc[];
extern struct Entry data_ov002_022d0170[];
extern struct State data_ov002_022ce1a8;
extern int func_0202e1e0(int);
extern int func_0202e2a4(int);
extern unsigned func_ov002_021b939c(unsigned);
extern int func_ov002_021bc5e4(int);
extern int func_ov002_021c1008(int,int,int);
extern void func_ov002_021d80e4(unsigned,unsigned);
extern void func_ov002_021d8384(int,int,int,int,int,int,int);
extern int func_ov002_021de390(int,int,int,int);
extern int func_ov002_021de588(struct Input *,int,int,int);
extern void func_ov002_021e267c(int,int,int,int);
extern void func_ov002_021e2ca4(int,int,int,int);
extern u16 func_ov002_0223dda4(struct node *,int);
extern int func_ov002_0223de48(struct Node *,int,int *);
extern int func_ov002_02257564(int,int,int);
int func_ov002_02226484(struct Input *self) {

    if (self->mode == 0) {
        if (func_ov002_0223de48((struct Node *)self,0,0)) {
            int pair = func_ov002_0223dda4((struct node *)self,0);
            int side = (u8)pair;
            int slot = (u8)((u16)pair >> 8);
            if (func_ov002_02257564((int)self,side,slot)) {
                unsigned offset = (side & 1) * 0x868;
                int stride = slot * 20;
                struct Row *row = (struct Row *)(data_ov002_022cf08c + offset + 0x30);
                int number = ((struct Row *)((char *)row + stride))->field * 2 + ((struct Row *)((char *)row + stride))->side;
                if (!func_ov002_021de588(self,side,slot,0x2000)) return 0;
                if (!func_0202e2a4(((struct Row *)((char *)row + stride))->id)) {
                    u16 value = *(u16 *)(data_ov002_022cf0c2 + offset + stride);
                    func_ov002_021e267c(self->side,self->code,1,(u16)(func_ov002_021c1008(side,slot,1) * 4 + number * 8 + value * 2 + 1));
                }
            }
        }
        return 0;
    } else {
        int side = (self->code == 0x1a02) ^ self->side;
        unsigned slot = self->flags >> 3;
        unsigned c = ((self->flags >> 2) & 1);
        unsigned b = ((self->flags >> 1) & 1);
        unsigned a = (self->flags & 1);
        unsigned pair = func_ov002_021b939c(slot);
        int id = data_ov002_022d0170[slot].id;
        switch (data_ov002_022ce1a8.state) {
        case 0x80: {
            int low = (u8)pair;
            int count = func_ov002_021bc5e4(side);
            int hi = (u8)((u16)pair >> 8);
            data_ov002_022ce1a8.count = count;
            if (hi != 15) return 0;
            if (count < 0) {
                func_ov002_021d80e4(low,slot);
                return 0;
            }
            func_ov002_021d8384(low,15,slot,side,count,a,b);
            return 0x7f;
        }
        case 0x7f:
            if (!func_0202e1e0(id)) {
                func_ov002_021de390(side,data_ov002_022ce1a8.count,0,self->code);
            } else if (side != c) {
                func_ov002_021e2ca4(side,data_ov002_022ce1a8.count,0,!(*(unsigned *)((char *)data_ov002_022cf0cc + (side & 1) * 0x868 + data_ov002_022ce1a8.count * 20) & 1));
            }
            return 0;
        }
    }
    return 0;
}






