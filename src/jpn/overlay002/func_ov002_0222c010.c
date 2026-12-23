struct Ov002Self;
struct Arg { unsigned short id; unsigned short side:1; unsigned short idx:5; unsigned short rest:10; };
struct State { char pad[0x5a8]; int mode; };
struct Index { char pad[0xb0]; unsigned short value; };
struct Command { char pad[0xd70]; int a,b,c; };
extern struct State data_ov002_022ce1a8;
extern struct Index data_ov002_022d0d8c;
extern struct Command data_ov002_022d008c;
extern void func_ov002_021ae320(int a,int b);
extern int func_ov002_021de3c0(int a,int b,int c);
/* Original caller supplies only two arguments to this four-parameter thunk. */
extern int func_ov002_021e0f5c();
extern int func_ov002_021e95b0(struct Ov002Self *self,int player,int idx);
extern int func_ov002_02257790(void *self, int (*fn)());
extern void func_ov002_02259274(int a,int b,int c);
extern int func_ov002_0225930c(void);
extern void func_ov002_0226ac6c(int a,int b,int c,int d);
extern void func_ov002_0226b168(int player, int slot);
int func_ov002_0222c010(struct Arg *self) {
 switch(data_ov002_022ce1a8.mode) {
 case 0x80:
  func_ov002_0226b168(self->side,self->idx);
  return 0x7f;
 case 0x7f:
  switch(data_ov002_022d0d8c.value) {
  case 1: func_ov002_0226ac6c(self->side,1,0,0); return 0;
  case 2: func_ov002_0226ac6c(1-self->side,1,0,1); return 0;
  case 3: func_ov002_021e0f5c(self->side,1); return 0;
  case 4: func_ov002_021e0f5c(1-self->side,1); return 0;
  case 5: return func_ov002_02257790(self,func_ov002_021e95b0) ? 0x7e : 0;
  case 6: func_ov002_021de3c0((int)self,self->side,self->idx); return 0;
  default: return 0;
  }
 case 0x7e:
  func_ov002_021ae320(self->side,0x62);
  func_ov002_02259274(self->side,self->id,(int)func_ov002_021e95b0);
  return 0x7d;
 case 0x7d:
  if (!func_ov002_0225930c()) return 0x7e;
  func_ov002_021de3c0((int)self,data_ov002_022d008c.a,data_ov002_022d008c.b+data_ov002_022d008c.c);
  return 0;
 default: return 0;
 }
}


