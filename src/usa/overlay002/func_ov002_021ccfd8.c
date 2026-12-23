typedef struct { unsigned short flags, index, value, bits; unsigned char pad[0x804]; int active; unsigned int state; } State;
extern State data_ov002_022ce870;
typedef struct { int flags; char pad[16]; } FlagRow;
typedef struct { FlagRow rows[10]; char tail[1952]; } PlayerFlags;
extern PlayerFlags data_ov002_022cf0cc[];
extern unsigned char data_ov002_022cd314[];
extern unsigned char data_ov002_022cd65c[];
typedef struct { unsigned char pad[0xce8]; int counter; } Counters;
extern Counters data_ov002_022d008c;
extern int func_ov002_0229acd0(int,int,int,int);
extern int func_ov002_0229c6e8(int);
extern void func_ov002_021c9aa0(int,int,int,int);
extern void func_ov002_021c9a4c(int,int,int);
extern void func_ov002_021b2b08(int,int);
extern unsigned int func_0202b824(int);
extern int func_ov002_021b0b24(int self,int arg1);
typedef struct { unsigned int id:13; unsigned int rest:19; unsigned short serial; unsigned short mode; unsigned short active; unsigned char pad[10]; } Slot;
typedef struct { unsigned char pad[48]; Slot cards[10]; unsigned char tail[1904]; } Player;
extern Player data_ov002_022cf08c[];
void func_ov002_021ccfd8(void) {
 int i;
 int c;
 unsigned int row;
 Slot *p;
 unsigned int id;
 int f;
 int flags; int a; int v; int b; int d;
 f = (data_ov002_022ce870.flags & 0x8000) ? 1 : 0;
 i = data_ov002_022ce870.index;
 row = i*0x14;
 id = data_ov002_022cf08c[f & 1].cards[i].id;
 p = &data_ov002_022cf08c[f & 1].cards[i];
 flags = data_ov002_022ce870.bits;
 a = flags & 1;
 b = flags & 2;
 c = flags & 4;
 d = flags & 8;
 v = data_ov002_022ce870.value;
 if (!id) { data_ov002_022ce870.active=0; return; }
 switch (data_ov002_022ce870.state) {
 case 0:
  if(a) { *(int *)(data_ov002_022cd314+0x24)=id; func_ov002_0229acd0(0x47,f,id,0); }
  if(c) func_ov002_0229acd0(0x47,f,id,1);
  ++data_ov002_022ce870.state;
  break;
 case 1:
  if(func_ov002_0229c6e8(0x47)) return;
  if(c) func_ov002_021c9aa0(f,i,1,1);
  if(b) func_ov002_021c9aa0(f,i,2,1);
  if(d) func_ov002_0229acd0(0x1a,(unsigned short)((f&1)|((i&31)<<1)|((v&1)<<14)|((p->mode&1)<<15)),1,0);
  else func_ov002_0229acd0(0x1a,(unsigned short)((f&1)|((i&31)<<1)|(((1-p->active)&1)<<14)|((p->mode&1)<<15)),b?0:1,0);
  ++data_ov002_022ce870.state;
  break;
 case 2:
  if(func_ov002_0229c6e8(0x1a)) return;
  if(!d) {
   p->active = p->active ? 0:1;
   if(p->active) p->serial=++data_ov002_022d008c.counter;
   else {
    func_ov002_021b2b08(f,i);
    if(f==*(int *)(data_ov002_022cd65c+4) && i<=4) func_ov002_021b0b24(0x1c,1);
   }
   if(i<=4) func_ov002_021c9aa0(f,i,0x13,p->active);
  }
  if(c) {
   if(func_0202b824(id)==0x16) func_ov002_021c9a4c(f,0x1a,1);
   func_ov002_0229acd0(0x43,f,id,1);
  }
  *(int *)((char *)&data_ov002_022cf0cc[f&1]+row) |= 0x100;
  ++data_ov002_022ce870.state;
  break;
 case 3:
  if(func_ov002_0229c6e8(0x43)) return;
  func_ov002_0229acd0(0x24,0,0,0);
  data_ov002_022ce870.active=0;
  break;
 }
}
