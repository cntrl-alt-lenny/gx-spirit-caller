typedef unsigned short u16;
struct Node0223def4 {
 u16 kind;
 u16 owner:1; u16 rest2:15;
 u16 pad4;
 u16 low6:8; u16 count:8;
 u16 arr8[5]; u16 f18;
};
struct State { char pad[0x5a8]; int state; int index; };
extern struct State data_ov002_022ce288;
extern int Ov002_FindInGrave(int player, int id);
extern int Ov002_GetCardWordByCopy(int unused0);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int func_ov002_021c33e4(int a, int b, int c);
extern int Ov002_CanSpecialSummon(int a);
extern void func_ov002_021e2b3c(void);
extern void func_ov002_021e2c5c(void);
extern int Ov002_GetTargetCopy(struct Node0223def4 *self, int idx);
extern void func_ov002_0227adb8(int side, void *p, int c, int d);
int func_ov002_0221af90(struct Node0223def4 *self) {
 int n;

 switch (self->kind) {
 case 0x138a: n=3; break;
 case 0x156a: n=2; break;
 case 0x18a4: n=3; break;
 }
 switch (data_ov002_022ce288.state) {
 case 0x80:
  if (Ov002_CountFreeMonsterZones(self->owner)<n) return 0;
  if (Ov002_CanSpecialSummon(self->owner)==0) return 0;
  for(n=0;n<self->count;n++) {
   int slot=Ov002_GetTargetCopy(self,n);
   int index=Ov002_FindInGrave(self->owner,slot);
   if(index<0) return 0;
   if(func_ov002_021c33e4(self->owner,self->owner,index)==0) return 0;
  }
  data_ov002_022ce288.index=0;
  func_ov002_021e2b3c();
  return 0x7f;
 case 0x7f:
  { int slot=Ov002_GetTargetCopy(self,data_ov002_022ce288.index); int card=Ov002_GetCardWordByCopy(slot); func_ov002_0227adb8(self->owner,(void *)card,1,self->kind<<16); }
  data_ov002_022ce288.index++;
  return data_ov002_022ce288.index<n ? 0x7f:0x7e;
 case 0x7e:
  func_ov002_021e2c5c();
  return 0;
 }
 return 0;
}


