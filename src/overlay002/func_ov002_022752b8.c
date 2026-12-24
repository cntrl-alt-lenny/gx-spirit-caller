#include "game/ov002_selection.h"

struct Card {
 u16 id;
 u16 player:1; u16 slot:5; u16 kind:6; u16 mode:2; u16 flag:1; u16 unused:1;
 u16 low:6; u16 value:9; u16 high:1;
 u16 pad;
 u32 a,b,c,extra;
};
extern char data_ov002_022d016c[];
extern int data_ov002_022cd744[];
extern int Ov002_AskYesNo(int x);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_CountTributesForSummon(int side,int card,int mode);
extern int func_ov002_021fd270(struct Card *,struct Card *);
extern int func_ov002_02271ab4(void);
int func_ov002_022752b8(void) {
 switch(data_ov002_022cd300.phase) {
 case 0: case 30:
  *(int *)(data_ov002_022d016c+0xd44)=0;
  if(data_ov002_022cd300.option==0 && (data_ov002_022cd300.mode==0 || Ov002_CountActiveCards(0x135d)!=0) && Ov002_CountTributesForSummon(data_ov002_022cd300.player,data_ov002_022cd300.card,1)>=3) {
   u16 id=data_ov002_022cd300.card;
   struct Card card={0};
   card.player=data_ov002_022cd300.player;
   card.slot=0;
   card.id=id;
   card.value=data_ov002_022cd300.index;
   card.mode=1;
   if(func_ov002_021fd270(&card,0)!=0) {
    if(data_ov002_022cd744[data_ov002_022cd300.player]==1) *(int *)(data_ov002_022d016c+0xd44)=1;
    else Ov002_AskYesNo(0x123);
   }
  }
  data_ov002_022cd300.count=0;
  data_ov002_022cd300.phase=1;
  return 0;
 case 1:
  if(*(int *)(data_ov002_022d016c+0xd44)!=0) data_ov002_022cd300.phase=31;
  else data_ov002_022cd300.phase=0;
  break;
 }
 return func_ov002_02271ab4();
}









