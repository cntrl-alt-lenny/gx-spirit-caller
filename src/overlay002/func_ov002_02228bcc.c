typedef unsigned short u16;
typedef unsigned char u8;
struct node { u16 kind; u16 owner:1; u16 slot:5; u16 category:6; u16 mode:2; u16 rest:2; u16 unused:6; u16 number:9; u16 last:1; u16 low:8; u16 count:8; u16 arr8[5]; u16 f18; unsigned f20; };
struct Arg;
struct Node;
struct Row { unsigned id:13; unsigned flag:1; unsigned pad:8; unsigned value:8; unsigned rest:2; u16 f4, f6, f8, f10; unsigned f12, f16; };
struct Player { char pad[48]; struct Row cards[11]; char tail[1884]; };
struct Entry { u16 id:13; u16 rest:3; u16 other; };
extern struct Player data_ov002_022cf16c[];
extern int data_ov002_022ce288[];
extern struct Entry data_ov002_022d0250[];
extern int func_0202e234(int x);
extern int func_0202e2f8(int unused0);
extern int func_ov002_021b947c(int);
extern int func_ov002_021bc6c4(int arg0);
extern int func_ov002_021c10e8(int,int,int);
extern int func_ov002_021d59cc(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
extern void func_ov002_021d81d4(unsigned arg0,unsigned arg1);
extern void func_ov002_021d8474(int a0,int a1,int a2,int a3,int a4,int a5,int a6);
extern int func_ov002_021de480(int arg0,int arg1,int arg2,int arg3);
extern int func_ov002_021de678(struct Arg *arg,int side,int index,int flags);
extern void func_ov002_021e2b3c(int unused0);
/* Original caller supplies no argument for the unused parameter. */
extern void func_ov002_021e2c5c();
extern void func_ov002_021e2d94(int arg0,int arg1,int arg2,int arg3);
extern u16 func_ov002_0223de94(struct node *arg0,int arg1);
extern int func_ov002_0223df38(struct Node *self,int idx,int *out);
extern int func_ov002_0225764c(int arg0,int arg1,int arg2);
int func_ov002_02228bcc(struct node *self) {
 int i;
 if (self->mode == 0) {
  int totals[2]={0,0};
  func_ov002_021e2b3c(0);
  for(i=0;i<self->count;i++) {
   if(func_ov002_0223df38((struct Node *)self,i,0)) {
    int pair=func_ov002_0223de94(self,i);
    int side=(u8)pair;
    int slot=(u8)((u16)pair >> 8);
    if(func_ov002_0225764c((int)self,side,slot) && func_ov002_021de678((struct Arg *)self,side,slot,0x2000)) {
     if(!func_0202e2f8(data_ov002_022cf16c[side & 1].cards[slot].id)) {
      int a=data_ov002_022cf16c[side & 1].cards[slot].f8;
      int b=data_ov002_022cf16c[side & 1].cards[slot].f6;
      int c=func_ov002_021c10e8(side,slot,1);
      int number=data_ov002_022cf16c[side & 1].cards[slot].value*2+data_ov002_022cf16c[side & 1].cards[slot].flag;
      totals[side]=(number << 3) + (c << 2) + (b << 1) + a;
     }
    }
   }
  }
  if(data_ov002_022cf16c[self->owner & 1].cards[self->slot].value*2+data_ov002_022cf16c[self->owner & 1].cards[self->slot].flag == self->number) {
   int j; for(j=0;j<2;j++) func_ov002_021d59cc(self->owner,self->slot,self->kind,3,(u16)totals[j]);
  }
  func_ov002_021e2c5c();
  return 0;
 }
 switch(data_ov002_022ce288[362]) {
 case 0x80:
  self->arr8[1]=0xffff;
  self->arr8[0]=self->arr8[1];
  for(i=0;i<2;i++) {
   int side=i ^ self->owner;
   int packed=(u16)(self->f20 >> ((1-side)*16));
   int number=packed >> 3;
   int flag=(packed >> 1)&1;
   int bit=packed&1;
   int pair=func_ov002_021b947c(number);
   int slot=(u8)((u16)pair >> 8);
   u8 oldside=pair&255;
   if(slot==15) {
    self->arr8[side]=func_ov002_021bc6c4(side);
    { int index=self->arr8[side]; if(index==0xffff) func_ov002_021d81d4(oldside,number);
    else func_ov002_021d8474(oldside,15,number,side,index,bit,flag); }
   }
  }
  return 0x7f;
 case 0x7f:
  for(i=0;i<2;i++) {
   int side=i ^ self->owner;
   if(self->arr8[side]!=0xffff) {
    int packed=(u16)(self->f20 >> ((1-side)*16));
    int number=packed>>3;
    int flag=(packed>>2)&1;
    if(!func_0202e234(data_ov002_022d0250[number].id)) func_ov002_021de480(side,self->arr8[side],0,self->kind);
    else if(side!=flag) { int index=self->arr8[side]; func_ov002_021e2d94(side,index,0,!(data_ov002_022cf16c[side&1].cards[index].f16&1)); }
   }
  }
  return 0;
 }
 return 0;
}
