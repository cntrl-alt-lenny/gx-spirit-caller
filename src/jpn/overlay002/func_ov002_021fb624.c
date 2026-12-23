typedef struct {
 unsigned short id;
 unsigned short side:1, index:5, rest:10;
 unsigned short pad4:6, slot:9, rest4:1;
 unsigned short f6, result;
} Self;
typedef struct { char pad[0x5b4]; int state; } State;
typedef struct { unsigned int pad:13, bit:1, pad2:8, id:8, pad3:2; } Entry;
typedef struct { char pad[12]; unsigned int count; char pad2[0x110]; Entry entries[466]; } Player;
typedef struct { char pad[0xd44]; int result; char pad2[0x28]; unsigned int side; int f_d74; unsigned int index; } Result;
extern State data_ov002_022ce1a8;
extern int data_ov002_022cd664[];
extern Result data_ov002_022d008c;
extern Player data_ov002_022cf08c[];
extern unsigned int data_ov002_022cf098[];
extern int func_ov002_021ff37c(Self *p, int unused1);
extern int func_ov002_0227dd08(Self *p);
extern int func_ov002_021ae3dc(int self, int idx);
extern void func_ov002_021df53c(int arg0, int arg1, int idx);
extern int func_ov002_02253600(void *self, int arg1, int arg2);
extern void func_ov002_021ae320(int a, int b);
extern void func_ov002_022903f0(int a, int b, int (*callback)(int,int,int));
extern void func_ov002_02259204(int arg0);
extern int func_ov002_0225930c(void);
extern int func_ov002_021e269c(int arg0, int arg1);
extern void func_ov002_021e267c(int player, int a, int b, int c);
extern int func_ov002_022106c4(int a, int b, int c);
int func_ov002_021fb624(Self *p, int arg1) {
 unsigned int i;
 int last, count;
 switch(data_ov002_022ce1a8.state) {
 case 0:
  if(func_ov002_021ff37c(p,arg1)==0) return -1;
  if(data_ov002_022cd664[p->side]==1) data_ov002_022d008c.result=func_ov002_0227dd08(p);
  else func_ov002_021ae3dc(250,p->slot);
  data_ov002_022ce1a8.state++;
  return 0;
 case 1:
  if(data_ov002_022d008c.result==0) return -1;
  func_ov002_021df53c(p->side,p->index,p->slot);
  count=0;
  i=0;
  if(i<*(unsigned int *)((char *)data_ov002_022cf098+(p->side & 1)*0x868)) {
   do {
    if(func_ov002_02253600(p->side,p->id,i)!=0) { last=i; count++; }
    i++;
   } while(i<data_ov002_022cf08c[p->side & 1].count);
  }
  if(count==0) return -1;
  if(count==1) {
   p->result=data_ov002_022cf08c[p->side & 1].entries[last].bit + data_ov002_022cf08c[p->side & 1].entries[last].id*2;
   data_ov002_022ce1a8.state=4;
   return 0;
  }
  data_ov002_022ce1a8.state++;
  return 0;
 case 2:
  func_ov002_021ae320(p->side,0x11e);
  if(data_ov002_022cd664[p->side]==1) func_ov002_022903f0(p->side,p->id,func_ov002_022106c4);
  else func_ov002_02259204((int)func_ov002_022106c4);
  data_ov002_022ce1a8.state++;
  return 0;
 case 3:
  if(func_ov002_0225930c()!=0) {
   p->result=data_ov002_022cf08c[data_ov002_022d008c.side & 1].entries[data_ov002_022d008c.index].bit + data_ov002_022cf08c[data_ov002_022d008c.side & 1].entries[data_ov002_022d008c.index].id*2;
   data_ov002_022ce1a8.state++;
   return 0;
  }
  data_ov002_022ce1a8.state--;
  return 0;
 case 4:
  func_ov002_021e269c(p->side,p->result);
  func_ov002_021e267c(p->side,p->id,5,p->slot);
  return 1;
 }
 return 0;
}

