typedef unsigned int u32;
typedef unsigned short u16;
struct Self { u16 id; u16 side:1; u16 rest:15; u16 f4, f6, index, count; };
struct State { char pad[0x5a8]; int phase, total; };
struct Result { char pad[0xd44]; int value; };
extern struct State data_ov002_022ce1a8;
extern struct Result data_ov002_022d008c;
extern int data_ov002_022cd664[];
extern void func_ov002_021ae320(int a, int b);
extern int func_ov002_021ae3a4(int x);
extern void func_ov002_021af8f0(int,int,int,int);
extern u32 *func_ov002_021aff6c(int id);
extern u32 func_ov002_021b4538(u32 x);
extern int func_ov002_021bc538(int arg0);
extern int func_ov002_021ca1d8(int a);
extern int func_ov002_021de318(int a,int b);
extern void func_ov002_021e2a4c(int unused0);
extern void func_ov002_021e2b6c(int unused0);
extern int func_ov002_022535a4(int ctx,int card_id,int arg2);
extern int func_ov002_0225761c(void *self);
extern int func_ov002_0227acc8(int side, void *p, int c, int d);
int func_ov002_0222ef90(struct Self *self) {
 int n;
 switch(data_ov002_022ce1a8.phase) {
 case 0x80:
  n=func_ov002_0225761c(self);
  n=func_ov002_021b4538(n & func_ov002_021de318((int)self,n));
  if(n==0) return 0;
  if(func_ov002_021ca1d8(self->side)==0) return 0;
  self->count=n;
  return 0x7f;
 case 0x7f:
  n=func_ov002_022535a4(self->side,self->id,0);
  if(n>=func_ov002_021bc538(self->side)) n=func_ov002_021bc538(self->side);
  if(n!=0) {
   int count=self->count;
   if(count>=n) count=n;
   self->count=count;
   if(data_ov002_022cd664[self->side]==1) data_ov002_022d008c.value=1;
   else func_ov002_021ae3a4(0x2f);
   return 0x7e;
  }
  func_ov002_021ae320(self->side,0x122);
  return 0;
 case 0x7e:
  if(data_ov002_022d008c.value==0) return 0;
  func_ov002_021ae320(self->side,0x11d);
  return 0x7d;
 case 0x7d:
  func_ov002_021af8f0(self->side,(self->count>=0x20?0x20:self->count)+0x27,self->id,0);
  return 0x7c;
 case 0x7c:
  func_ov002_021e2a4c((int)self);
  data_ov002_022ce1a8.total=data_ov002_022d008c.value;
  self->index=0;
 case 0x7b:
  if(self->index<data_ov002_022ce1a8.total) {
   u32 *p=func_ov002_021aff6c(self->index+1);
   func_ov002_0227acc8(self->side,p,1,self->id<<16);
   self->index++;
   return 0x7b;
  }
  func_ov002_021e2b6c(data_ov002_022ce1a8.total);
  return 0;
 }
 return 0;
}


