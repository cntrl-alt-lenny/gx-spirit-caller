typedef struct {
 unsigned short id;
 unsigned short side:1;
 unsigned short index:5;
 unsigned short rest:10;
 unsigned int pad;
 unsigned short masks[2];
 unsigned short count;
} Self;
typedef struct { char pad[0x5b4]; int state; } State;
typedef struct { char pad[0xd6c]; int side, row, index, extra; } Command;
extern State data_ov002_022ce1a8;
extern Command data_ov002_022d008c;
extern int data_ov002_022cd664[];
extern void func_ov002_021ae320(int a, int b);
extern void func_ov002_021dec40(unsigned short *p, int arg1);
extern int func_ov002_021e7494(void *arg0, int arg1, int arg2);
extern int func_ov002_022574e0(int a0, int a1, int a2);
extern int func_ov002_02257790(void *self, int (*fn)());
extern void func_ov002_02259274(int arg0, int arg1, int arg2);
extern int func_ov002_0225930c(void);
extern void func_ov002_0225968c(int bit0, int val5, int val8, int flag);
int func_ov002_021f7208(Self *self, Self *other) {
 int row, index, extra;
 switch (data_ov002_022ce1a8.state) {
 case 0:
  self->masks[1]=0;
  self->masks[0]=0;
  self->count=0;
  func_ov002_021ae320(self->side,0x3a);
  data_ov002_022ce1a8.state++;
 case 1:
  if (data_ov002_022cd664[self->side] == 1 && self->side == other->side && func_ov002_022574e0((int)self,other->side,other->index)) {
   data_ov002_022d008c.side=self->side;
   func_ov002_0225968c(other->side,other->index,0,0xb);
   data_ov002_022ce1a8.state++;
   return 0;
  }
  func_ov002_02259274(self->side,self->id,(int)func_ov002_021e7494);
  data_ov002_022ce1a8.state++;
  return 0;
 case 2:
  if (func_ov002_0225930c()) {
   row=data_ov002_022d008c.row;
   index=data_ov002_022d008c.index;
   extra=data_ov002_022d008c.extra;
   self->count++;
   index += extra;
   self->masks[row] |= 1 << index;
   if (data_ov002_022cd664[self->side] == 1) {
    data_ov002_022ce1a8.state++;
    return 0;
   }
   if (func_ov002_02257790(self,func_ov002_021e7494) == 0) {
    data_ov002_022ce1a8.state++;
    return 0;
   }
   data_ov002_022ce1a8.state--;
   return 0;
  }
  if (self->count == 0) {
   data_ov002_022ce1a8.state=0;
   return 0;
  }
  data_ov002_022ce1a8.state++;
  return 0;
 case 3:
  func_ov002_021dec40((unsigned short *)self,self->masks[0]|(self->masks[1]<<16));
  self->masks[0]=self->count;
  data_ov002_022ce1a8.state++;
  return 0;
 }
 return 1;
}


