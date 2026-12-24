#include "game/ov002_selection.h"

struct Phase { u32 phase:8; u32 rest:24; };
extern struct Phase data_ov002_022cd318;
extern int data_ov002_022cd744[];
extern int data_ov002_022c8604[];
extern unsigned short data_ov002_022cd30a[];
extern struct { char pad[0xd60]; int result; char pad2[12]; int a,b; } data_ov002_022d016c;
extern int Card_GetName(int a0);
extern void func_ov002_021ae400(int a, int b);
extern int Ov002_FindCard(int id);
extern void Ov002_TributeHandCard(int a, int b, int c);
extern int Ov002_TributeOwnSlots(int arg0, int arg1);
extern void func_ov002_022592ec(int arg0);
extern int Ov002_IsTargetPicked(void);
extern int func_ov002_02270fcc(int player, int a, int b);
extern void Ov002_AiPickTarget(int a, int b, int (*cb)(int,int,int));
extern int func_ov002_0229ade0(int command, int a, int b, int c);
extern void Ov002_FormatText(char *out, int format, int text);
int func_ov002_0227352c(void) {
 char text[256];
 switch(data_ov002_022cd300.phase) {
 case 0:
  if(data_ov002_022cd744[data_ov002_022cd300.player] == 1)
   Ov002_AiPickTarget(data_ov002_022cd300.player,data_ov002_022cd300.card,func_ov002_02270fcc);
  else {
   Ov002_FormatText(text,0xd3,Card_GetName(data_ov002_022c8604[data_ov002_022cd300.count]));
   func_ov002_021ae400(data_ov002_022cd300.player,(int)text);
   func_ov002_022592ec((int)func_ov002_02270fcc);
  }
  data_ov002_022cd318.phase++;
  return 0;
 case 1:
  if(Ov002_IsTargetPicked() != 0) {
   data_ov002_022cd30a[data_ov002_022cd300.count] = data_ov002_022d016c.result;
   func_ov002_0229ade0(0x28,data_ov002_022d016c.a,data_ov002_022d016c.b,data_ov002_022d016c.result);
   if(++data_ov002_022cd300.count < 3) { data_ov002_022cd318.phase--; return 0; }
   data_ov002_022cd318.phase++;
   return 0;
  }
  data_ov002_022cd318.phase--;
  return 0;
 case 2: {
  int i;
  int mask = 0;
  for(i=0;i<data_ov002_022cd300.count;i++) {
   int pair = Ov002_FindCard(data_ov002_022cd300.refs[i]);
   unsigned char slot = (unsigned short)pair >> 8;
   if(slot <= 10) mask |= 1 << (slot + ((unsigned char)pair << 4));
   else Ov002_TributeHandCard((unsigned char)pair,(unsigned short)((unsigned int)pair >> 16),0);
  }
  Ov002_TributeOwnSlots(data_ov002_022cd300.player,mask);
  data_ov002_022cd318.phase++;
  return 0;
 }
 case 3:
  data_ov002_022cd300.count=0;
  return 1;
 }
 return 0;
}

