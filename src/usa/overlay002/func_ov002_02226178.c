typedef unsigned short u16;
typedef unsigned char u8;
struct Input { u16 code; u16 side:1; u16 kind:5; u16 pad:10; u16 skip:6; u16 number:9; u16 rest:1; };
struct Record { unsigned card:13; unsigned bit:1; unsigned pad:8; unsigned value:8; unsigned rest:2; };
struct Row { struct Record rec; char tail[16]; };
struct Entry { u16 id:13; u16 pad:3; u16 other; };
struct State { char pad[0x5a8]; int state; int count; };
struct node; struct Node;
extern struct State data_ov002_022ce1a8;
extern char data_ov002_022cf08c[];
extern struct Entry data_ov002_022d0170[];
extern int data_ov002_022cd65c[];
extern int func_ov002_021b0b24(int,int);
extern int func_ov002_021bc5e4(int);
extern int func_ov002_021bcf50(int);
extern int func_ov002_021ca1d8(int a);
extern int func_ov002_021d58dc(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
extern int func_ov002_021d5c68(int,int,int,int);
extern int func_ov002_021de390(int,int,int,int);
extern int func_ov002_021dec64(int,int,int,int,int);
extern int func_ov002_021e788c(struct Input *,int,int);
extern u16 func_ov002_0223dda4(struct node *,int);
extern int func_ov002_0223de48(struct Node *,int,int *);
extern void func_ov002_0227ab74(int,struct Record *,int,int,unsigned);
int func_ov002_02226178(struct Input *self, int unused1) {
    switch (data_ov002_022ce1a8.state) {
    case 0x80: {
        unsigned kind = self->kind; unsigned side = self->side;
        unsigned number = self->number;
        struct Row *row = (struct Row *)(data_ov002_022cf08c + (side & 1) * 0x868 + 0x30);
        if (number != row[kind].rec.value * 2 + row[kind].rec.bit) return 0;
        if (kind <= 4) {
            if (func_ov002_0223de48((struct Node *)self,0,0)) {
                int pair = func_ov002_0223dda4((struct node *)self,0);
                int low = (u8)pair;
                int high = (u8)((u16)pair >> 8);
                data_ov002_022ce1a8.count = func_ov002_021bcf50(self->side);
                if (func_ov002_021e788c(self,low,high) == 1 && data_ov002_022ce1a8.count >= 0) {
                    func_ov002_021dec64((int)self,self->side,self->kind,self->side,data_ov002_022ce1a8.count);
                    func_ov002_021d5c68(self->side,(u16)((u8)self->side | ((u8)data_ov002_022ce1a8.count << 8)),(u16)((u8)low | ((u8)high << 8)),11);
                    return 0x7f;
                }
            }
        } else {
            data_ov002_022ce1a8.count = func_ov002_021bc5e4(side);
            if (func_ov002_021ca1d8(self->side)) {
                if (data_ov002_022ce1a8.count >= 0) {
                    func_ov002_0227ab74(self->side,&((struct Row *)(data_ov002_022cf08c + (self->side & 1) * 0x868 + 0x30))[self->kind].rec,1,0,0);
                } else {
                    func_ov002_021de390(self->side,self->kind,0,0);
                }
                return 0x7f;
            }
        }
        return 0;
    }
    case 0x7f:
        func_ov002_021d58dc(self->side,data_ov002_022ce1a8.count,0xfb6,2,0);
        if (self->code != data_ov002_022d0170[self->number].id) {
            func_ov002_021de390(self->side,data_ov002_022ce1a8.count,0,0);
        }
        if (self->side == data_ov002_022cd65c[1]) {
            if (data_ov002_022ce1a8.count >= 5) func_ov002_021b0b24(0x30,1);
            func_ov002_021b0b24(0x31,1);
        }
        return 0;
    }
    return 0;
}



