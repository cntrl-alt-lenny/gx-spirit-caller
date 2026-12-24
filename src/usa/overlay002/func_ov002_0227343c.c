#include "../game/ov002_selection.h"

struct Phase { u32 phase:8; u32 rest:24; };
extern struct Phase data_ov002_022cd238;
extern int data_ov002_022cd664[];
extern int data_ov002_022c84f4[];
extern unsigned short data_ov002_022cd22a[];
extern struct { char pad[0xd60]; int result; char pad2[12]; int a,b; } data_ov002_022d008c;
extern int Card_GetName(int a0);
extern void func_ov002_021ae320(int a, int b);
extern int Ov002_FindCard(int id);
extern void Ov002_TributeHandCard(int a, int b, int c);
extern int Ov002_TributeOwnSlots(int arg0, int arg1);
extern void func_ov002_02259204(int arg0);
extern int Ov002_IsTargetPicked(void);
extern int func_ov002_02270edc(int player, int a, int b);
extern void Ov002_AiPickTarget(int a, int b, int (*cb)(int,int,int));
extern int func_ov002_0229acd0(int command, int a, int b, int c);
extern void Ov002_FormatText(char *out, int format, int text);
int func_ov002_0227343c(void) {
 char text[256];
 switch(data_ov002_022cd220.phase) {
 case 0:
  if(data_ov002_022cd664[data_ov002_022cd220.player] == 1)
   Ov002_AiPickTarget(data_ov002_022cd220.player,data_ov002_022cd220.card,func_ov002_02270edc);
  else {
   Ov002_FormatText(text,0xd3,Card_GetName(data_ov002_022c84f4[data_ov002_022cd220.count]));
   func_ov002_021ae320(data_ov002_022cd220.player,(int)text);
   func_ov002_02259204((int)func_ov002_02270edc);
  }
  data_ov002_022cd238.phase++;
  return 0;
 case 1:
  if(Ov002_IsTargetPicked() != 0) {
   data_ov002_022cd22a[data_ov002_022cd220.count] = data_ov002_022d008c.result;
   func_ov002_0229acd0(0x28,data_ov002_022d008c.a,data_ov002_022d008c.b,data_ov002_022d008c.result);
   if(++data_ov002_022cd220.count < 3) { data_ov002_022cd238.phase--; return 0; }
   data_ov002_022cd238.phase++;
   return 0;
  }
  data_ov002_022cd238.phase--;
  return 0;
 case 2: {
  int i;
  int mask = 0;
  for(i=0;i<data_ov002_022cd220.count;i++) {
   int pair = Ov002_FindCard(data_ov002_022cd220.refs[i]);
   unsigned char slot = (unsigned short)pair >> 8;
   if(slot <= 10) mask |= 1 << (slot + ((unsigned char)pair << 4));
   else Ov002_TributeHandCard((unsigned char)pair,(unsigned short)((unsigned int)pair >> 16),0);
  }
  Ov002_TributeOwnSlots(data_ov002_022cd220.player,mask);
  data_ov002_022cd238.phase++;
  return 0;
 }
 case 3:
  data_ov002_022cd220.count=0;
  return 1;
 }
 return 0;
}

