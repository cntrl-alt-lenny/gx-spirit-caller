typedef struct {
 unsigned short id;
 unsigned short side:1;
 unsigned short index:5;
 unsigned short rest:10;
 unsigned short pad6:6;
 unsigned short value:9;
 unsigned short top:1;
 unsigned short pad;
 unsigned short amount;
 unsigned short padA;
 unsigned short choice;
} Self;
typedef struct { char pad[0x5b4]; int state; } State;
typedef struct { char pad[0xcec]; int side; int pad0[2]; unsigned int phase; char pad1[0x48]; int choice; } Command;
extern State data_ov002_022ce1a8;
extern Command data_ov002_022d008c;
extern int data_ov002_022cd664[];
extern char data_ov002_022cf08c[],data_ov002_022cf098[],data_ov002_022cf09c[];
extern int func_ov002_021fdb18(Self *);
extern void func_ov002_021ae320(int,int);
extern int Ov002_CountFittingSlots(void *);
extern int Ov002_CountListableCards(void *,int,int);
extern int Ov002_CountFaceUpMonstersWhere(int,int (*)(int));
extern int Card_IsElementalOrDestinyHero(void *);
extern int Ov002_CountMonsters(int);
extern int Ov002_CountFittingSlotsOf(int,int);
extern int func_ov002_021f4170(int,int);
extern int func_ov002_021ae434(int,int,int,int,int,int);
extern void func_ov002_0226afe0(int,int,int);
extern void Ov002_QueueCardActivation(int,int,int);
extern void Ov002_QueueLoseLifePointsAsCost(int,int);
#define COUNT(sym,side) (*(int *)((sym)+((side)&1)*0x868))
int func_ov002_021f772c(Self *self, int unused1) {
 int flags;
 int text;
 switch (data_ov002_022ce1a8.state) {
 case 0:
  if (func_ov002_021fdb18(self)) {
   func_ov002_021ae320(self->side,0x107);
   return -1;
  }
  flags=4;
  switch (self->id) {
  case 0x1388:
   if (Ov002_CountFittingSlots(self)) {
    if (COUNT(data_ov002_022cf08c,self->side)>1000) flags|=1;
   }
   if (COUNT(data_ov002_022cf08c,self->side)>1) flags|=2;
   break;
  case 0x1532:
   if (COUNT(data_ov002_022cf098,1-self->side)) flags|=1;
   if (COUNT(data_ov002_022cf09c,1-self->side)) flags|=2;
   break;
  case 0x161e:
   if (Ov002_CountFittingSlots(self)) flags|=1;
   if (COUNT(data_ov002_022cf09c,1-self->side)) flags|=2;
   break;
  case 0x1656:
   if (Ov002_CountFittingSlots(self)) flags|=1;
   if (COUNT(data_ov002_022cf09c,1-self->side)) flags|=2;
   break;
  case 0x1685:
   if (Ov002_CountFittingSlots(self)) flags|=1;
   if (COUNT(data_ov002_022cf09c,1-self->side)) flags|=2;
   break;
  case 0x1686:
   if (COUNT(data_ov002_022cf09c,self->side)) flags|=1;
   if (Ov002_CountListableCards(self->side,self->id,0)) flags|=2;
   break;
  case 0x1a80:
   if (Ov002_CountFaceUpMonstersWhere(self->side,(int (*)(int))Card_IsElementalOrDestinyHero)>1) {
    if (Ov002_CountFittingSlots(self)) flags|=1;
   }
   if (COUNT(data_ov002_022cf09c,self->side)) flags|=2;
   break;
  }
  if (data_ov002_022cd664[self->side]==1) {
   data_ov002_022d008c.choice=2;
   switch (self->id) {
   case 0x1686:
    if (Ov002_CountListableCards(self->side,self->id,1)) data_ov002_022d008c.choice=0;
    else if (flags&2) data_ov002_022d008c.choice=1;
    break;
   case 0x1532:
    if (flags&1) data_ov002_022d008c.choice=0;
    else if (flags&2) data_ov002_022d008c.choice=1;
    break;
   case 0x1388:
    if ((flags&2) && data_ov002_022d008c.side==self->side && data_ov002_022d008c.phase<=3 && Ov002_CountMonsters(1-self->side)==0) data_ov002_022d008c.choice=1;
    else if ((flags&1) && Ov002_CountFittingSlotsOf((int)self,1-self->side)) data_ov002_022d008c.choice=0;
    break;
   case 0x161e: case 0x1685:
    if ((flags&1) && Ov002_CountFittingSlotsOf((int)self,1-self->side)) data_ov002_022d008c.choice=0;
    else if (flags&2) data_ov002_022d008c.choice=1;
    break;
   case 0x1656:
    if (Ov002_CountFittingSlotsOf((int)self,1-self->side)) data_ov002_022d008c.choice=0;
    break;
   case 0x1a80:
    if ((flags&2) && Ov002_CountListableCards(self->side,self->id,0)) data_ov002_022d008c.choice=1;
    if ((flags&1) && Ov002_CountFittingSlotsOf((int)self,1-self->side)) data_ov002_022d008c.choice=0;
    break;
   }
  } else {
   text=func_ov002_021f4170(self->id,0);
   func_ov002_021ae434(0x103,text,func_ov002_021f4170(self->id,1),0x1ac,0,flags);
  }
  data_ov002_022ce1a8.state++;
  return 0;
 case 1:
  self->choice=data_ov002_022d008c.choice+1;
  func_ov002_0226afe0(1-self->side,self->id,data_ov002_022d008c.choice);
  data_ov002_022ce1a8.state++;
  return 0;
 case 2:
  if (self->choice==3) return -1;
  Ov002_QueueCardActivation(self->side,self->index,self->value);
  if (self->id==0x1388) {
   if (self->choice==1) Ov002_QueueLoseLifePointsAsCost(self->side,1000);
   if (self->choice==2) {
    self->amount=COUNT(data_ov002_022cf08c,self->side)-1;
    Ov002_QueueLoseLifePointsAsCost(self->side,COUNT(data_ov002_022cf08c,self->side)-1);
   }
  }
  return 1;
 }
 return 0;
}

