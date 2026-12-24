typedef unsigned short u16;
struct Node0223def4 {
 u16 kind;
 u16 owner:1; u16 rest2:15;
 u16 pad4;
 u16 low6:8; u16 count:8;
 u16 arr8[5]; u16 f18;
};
struct State { char pad[0x5a8]; int state; int index; };
extern struct State data_ov002_022ce1a8;
extern int func_ov002_021b98d4(int player, int id);
extern int func_ov002_021b9a84(int unused0);
extern int func_ov002_021bc538(int arg0);
extern int func_ov002_021c3304(int a, int b, int c);
extern int func_ov002_021ca1d8(int a);
extern void func_ov002_021e2a4c(int unused0);
extern void func_ov002_021e2b6c(int unused0);
extern int func_ov002_0223de04(struct Node0223def4 *self, int idx);
extern void func_ov002_0227acc8(int side, void *p, int c, int d);
int func_ov002_0221aea0(struct Node0223def4 *self) {
 int n;

 switch (self->kind) {
 case 0x138a: n=3; break;
 case 0x156a: n=2; break;
 case 0x18a4: n=3; break;
 }
 switch (data_ov002_022ce1a8.state) {
 case 0x80:
  if (func_ov002_021bc538(self->owner)<n) return 0;
  if (func_ov002_021ca1d8(self->owner)==0) return 0;
  for(n=0;n<self->count;n++) {
   int slot=func_ov002_0223de04(self,n);
   int index=func_ov002_021b98d4(self->owner,slot);
   if(index<0) return 0;
   if(func_ov002_021c3304(self->owner,self->owner,index)==0) return 0;
  }
  data_ov002_022ce1a8.index=0;
  func_ov002_021e2a4c((int)&data_ov002_022ce1a8);
  return 0x7f;
 case 0x7f:
  { int slot=func_ov002_0223de04(self,data_ov002_022ce1a8.index); int card=func_ov002_021b9a84(slot); func_ov002_0227acc8(self->owner,(void *)card,1,self->kind<<16); }
  data_ov002_022ce1a8.index++;
  return data_ov002_022ce1a8.index<n ? 0x7f:0x7e;
 case 0x7e:
  func_ov002_021e2b6c((int)&data_ov002_022ce1a8);
  return 0;
 }
 return 0;
}


