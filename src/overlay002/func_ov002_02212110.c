typedef unsigned short u16;
typedef unsigned char u8;
struct Slot { u16 side:1; u16 kind:4; u16 number:9; u16 state:2; };
struct Node { u16 id; u16 side:1; u16 slot:5; u16 rest:10; u16 low:6; u16 number:9; u16 high:1; };
struct Row { unsigned id:13; unsigned bit13:1; unsigned pad:8; unsigned field:8; unsigned rest:2; char tail[16]; };
struct Player { char prefix[48]; struct Row rows[5]; char tail[2004]; };
typedef struct { u16 f0; u16 flag0:1; u16 field:5; u16 :10; } Card021c1e44;
extern char data_ov002_022cf16c[];
extern int func_ov002_0223df38(struct Node *self, int idx, int *out);
extern int func_ov002_0225764c(int arg0, int arg1, int arg2);
extern int func_ov002_021d59cc(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
extern int func_ov002_021c1e44(Card021c1e44 *a0, int a1, int a2);
extern int func_ov002_021c1a2c(int a, int b, int c);
extern void func_ov002_0226b11c(int unused0, int unused1);
int func_ov002_02212110(struct Node *self) {
 int pair;
 int side;
 int slot;

 struct Row *row = ((struct Player *)data_ov002_022cf16c)[self->side & 1].rows;
 if (self->number != row[self->slot].field * 2 + row[self->slot].bit13) return 0;
 if (func_ov002_0223df38(self,0,&pair)) {
  side=pair & 0xff;
  slot=(u8)((u16)pair >> 8);
  if (func_ov002_0225764c((int)self,side,slot)) {
   int mode=6;
   switch (self->id) {
   case 0x1243: case 0x16a2: case 0x17ff: case 0x180f: case 0x184b: case 0x1a9c: mode=7; break;
   }
   func_ov002_021d59cc(side,slot,(u16)((u8)self->side | ((u8)self->slot << 8)),(u16)((u8)(mode & 0xf) | 0x10),0);
   if (self->id==0x1a9c && side!=self->side) {
    if (!func_ov002_021c1e44((Card021c1e44 *)self,side,slot)) {
     if (func_ov002_021c1a2c(side,slot,self->id)) func_ov002_0226b11c(side,slot);
    }
   }
   return 0;
  }
 }
 return 0;
}
