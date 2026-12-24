#include "../game/ov002_duel.h"
#include "../game/ov002_selection.h"

struct Phase { u32 phase:8; u32 rest:24; };
extern struct Phase data_ov002_022cd238;
extern int data_ov002_022cd664[];

extern int Card_GetName(int a0);
extern void func_ov002_021ae320(int a, int b);
extern void func_ov002_02259204(int arg0);
extern int Ov002_IsTargetPicked(void);
extern int func_ov002_022712b8(int player, int a, int b);
extern void Ov002_AiPickTarget(int a, int b, int (*cb)(int,int,int));
extern int func_ov002_0229acd0(int a, int b, int c, int d);
extern void Ov002_FormatText(char *out, int format, int text);
int func_ov002_022736ec(void) {
 char text2[256], text[256];
 int a,b,c;
 Ov002Slot *entries;
 Ov002Slot *entry;
 u32 v;
 switch(data_ov002_022cd220.phase) {
 case 0:
  if(data_ov002_022cd664[data_ov002_022cd220.player] == 1)
   Ov002_AiPickTarget(data_ov002_022cd220.player,data_ov002_022cd220.card,func_ov002_022712b8);
  else {
   Ov002_FormatText(text,0xda,Card_GetName(0x13e5));
   Ov002_FormatText(text2,(int)text,Card_GetName(0x13e7));
   func_ov002_021ae320(data_ov002_022cd220.player,(int)text2);
   func_ov002_02259204((int)func_ov002_022712b8);
  }
  data_ov002_022cd238.phase++;
  return 0;
 case 1:
  if(Ov002_IsTargetPicked() == 0) return -1;
  a=data_ov002_022cf08c.selectedPlayer;
  b=data_ov002_022cf08c.selectedArea;
  c=data_ov002_022cf08c.selectedIndex;
  entries=data_ov002_022cf08c.players[a&1].slots;
  b=b+c;
  entry=&entries[b];
  func_ov002_0229acd0(0x28,a,b,entry->card.index*2+entry->card.player);
  data_ov002_022cd220.count=1;
  data_ov002_022cd220.list[0]=(unsigned char)a|((unsigned char)b<<8);
  data_ov002_022cd238.phase++;
  return 0;
 case 2:
  if(data_ov002_022cd664[data_ov002_022cd220.player] == 1)
   Ov002_AiPickTarget(data_ov002_022cd220.player,data_ov002_022cd220.card,func_ov002_022712b8);
  else {
   func_ov002_021ae320(data_ov002_022cd220.player,4);
   func_ov002_02259204((int)func_ov002_022712b8);
  }
  data_ov002_022cd238.phase++;
  return 0;
 case 3:
  if(Ov002_IsTargetPicked() != 0) {
   a=data_ov002_022cf08c.selectedPlayer;
   b=data_ov002_022cf08c.selectedArea;
  c=data_ov002_022cf08c.selectedIndex;
  entries=data_ov002_022cf08c.players[a&1].slots;
  b=b+c;
   entry=&entries[b];
   func_ov002_0229acd0(0x28,a,b,entry->card.index*2+entry->card.player);
   data_ov002_022cd220.count=2;
   data_ov002_022cd220.list[1]=(unsigned char)a|((unsigned char)b<<8);
   return 1;
  }
  data_ov002_022cd220.phase=0;
  func_ov002_0229acd0(0x29,0,0,0);
  return 0;
 }
 return 0;
}
