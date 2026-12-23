typedef unsigned short u16;
struct node { u16 id; u16 side:1; u16 rest:15; u16 pad[4]; u16 result; };
struct Node;
struct Player { char pad[0x120]; unsigned cards[466]; };
extern struct { char pad[0x5a8]; int mode; } data_ov002_022ce1a8;
extern int data_ov002_022cd664[];
extern struct Player data_ov002_022cf08c[];
extern struct { char pad[0xd78]; int index; } data_ov002_022d008c;
extern int func_ov002_0223de48(struct Node *, int, int *);
extern u16 func_ov002_0223dda4(struct node *, int);
extern int func_ov002_02257564(int, int, int);
extern int func_ov002_021c8400(int player, int slot);
extern int func_ov002_022106c4(int, int, int);
extern void func_ov002_021ae320(int, int);
extern void func_ov002_02259204(int);
extern int func_ov002_0225930c(void);
extern int func_ov002_0227acc8(int side, void *p, int c, int d);
extern void func_ov002_022903f0(int, int, int (*)(int,int,int));
int func_ov002_022332c4(struct node *self) {
 int v, lo, hi;
 switch (data_ov002_022ce1a8.mode) {
 case 0x80:
  if (func_ov002_0223de48((struct Node *)self,0,0)) {
   v=func_ov002_0223dda4(self,0);
   lo=v & 0xff;
   hi=((u16)v >> 8) & 0xff;
   if (func_ov002_02257564((int)self,lo,hi)) {
    self->result=func_ov002_021c8400(lo,hi);
    return 0x7f;
   }
  }
  return 0;
 case 0x7f:
  if (data_ov002_022cd664[self->side]==1) {
   func_ov002_022903f0(self->side,self->id,func_ov002_022106c4);
  } else {
   func_ov002_021ae320(self->side,0x11e);
   func_ov002_02259204((int)func_ov002_022106c4);
  }
  return 0x7e;
 case 0x7e:
  if (!func_ov002_0225930c()) return 0x7f;
  func_ov002_0227acc8(self->side,&data_ov002_022cf08c[self->side & 1].cards[data_ov002_022d008c.index],1,self->id << 16);
  return 0;
 }
 return 0;
}

