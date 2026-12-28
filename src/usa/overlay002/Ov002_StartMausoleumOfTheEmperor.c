#include "../game/ov002_duel.h"

typedef struct {
 unsigned short f0;
 unsigned short side:1, pad1:13, flip:1, pad2:1;
 unsigned short f4,f6; unsigned short result;
} Self;
typedef struct { char pad[0x5b4]; int state; } State;
extern State gOv002_Chain;

extern int gOv002_PlayerTypes[];
extern int Ov002_AskForNumberWithStep(int text,int secondText,int minimum,int maximum,int step);
extern void Ov002_QueueLoseLifePointsAsCost(int player,int amount);
extern int Ov002_GetNormalSummonOrSetMaskByMode(int player,int copy,int mode,int option);
int Ov002_StartMausoleumOfTheEmperor(Self *p) {
 int side = p->side ^ p->flip;
 unsigned int i;
 int level, mask, first, last, threshold;
 Ov002Player *player;
 Ov002CardWord *entry;
 switch(gOv002_Chain.state) {
 case 0:
  threshold=1000;
  player=&gOv002_Duel.players[side & 1];
  mask=0; first=0; last=0;
  for(level=1;level<=3;level++) {
   if(player->lifePoints <= threshold) break;
   i=0;
   if(i<player->handCount) {
   entry=player->hand;
   do {
    if(Ov002_GetNormalSummonOrSetMaskByMode(side,entry->player + entry->index * 2,1,level)) {
     mask |= 1 << level;
     if(first==0) first=level;
     last=level;
    }
    i++; entry++;
   } while(i<player->handCount);
   }
   threshold+=1000;
  }
  if(mask!=0) {
   if(last==first || gOv002_PlayerTypes[side]==1) gOv002_Duel.dialogResult=last;
   else Ov002_AskForNumberWithStep(0x12d,0x12e,first,last,(mask==10)+1);
   gOv002_Chain.state++;
   return 0;
  }
  break;
 case 1:
  p->result=gOv002_Duel.dialogResult;
  Ov002_QueueLoseLifePointsAsCost(side,p->result*1000);
  break;
 }
 return 1;
}
