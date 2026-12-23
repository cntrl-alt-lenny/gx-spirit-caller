#include "../game/ov004_core.h"

typedef struct { char pad[0x38]; int current; char pad2[0xbfc]; int saved; } State;
extern State data_02103fcc;
extern int func_0203499c(int a, int b);
extern int func_02034838(int p0, void *p1, int p2);
extern int func_020371b8(int a0, int r1, int r2, int r3);
extern void func_02012420(int index, unsigned char *src);
extern int func_02046a58(void);
extern void func_ov004_021c9cac(int x);
extern int func_ov004_021c9cbc(void);
extern void func_ov004_021c9e10(int selfv);
extern void func_ov004_021cddf0(int index);
extern int func_ov004_021d61cc(int type);
extern void func_ov004_021d6298(int index, char *src);
extern int func_ov004_021d6330(Ov004Record *record);
extern void func_ov004_021d637c(Ov004Record *out);
extern int func_ov004_021d6608(short arg0);
int func_ov004_021d6648(void) {
 struct { unsigned short type; unsigned char payload[510]; } msg;
 Ov004Scene *base = &data_ov004_0220b2a0;
 if (!func_0203499c(3, (int)&msg)) return 0;
 switch (msg.type) {
 case 2: base->unk220 = 1; break;
 case 3:
  base->unk230 = *(unsigned short *)(msg.payload);
  base->unk228 = 0;
  func_ov004_021c9e10(0xea);
  func_020371b8(0x48,-1,0,1);
  break;
 case 4:
  if (*(unsigned short *)(msg.payload) == 0xffff) {
   base->unk64 = 1;
   func_ov004_021c9cac(1);
   func_020371b8(0x42,-1,0,1);
  } else {
   base->unk230 = *(unsigned short *)(msg.payload);
   base->unk228 = 1;
   func_ov004_021c9e10(0xeb);
   func_020371b8(0x3a,-1,0,1);
  }
  break;
 case 0:
  func_ov004_021d6298(1,(char *)&msg);
  data_ov004_0220b2a0.unk74 = 1;
  if(base->screen) { func_ov004_021cddf0(0); func_ov004_021cddf0(1); }
  func_020371b8(0x54,-1,0,1);
  func_ov004_021d61cc(1);
  if(func_ov004_021d6330(&base->opponent)>=0) { base->recordsChanged=1; func_ov004_021d637c(&base->opponent); }
  break;
 case 1:
  func_ov004_021d6298(0,(char *)&msg);
  data_ov004_0220b2a0.unk74 = 1;
  if(base->screen) { func_ov004_021cddf0(0); func_ov004_021cddf0(1); }
  func_020371b8(0x54,-1,0,1);
  func_ov004_021d6608(6);
  if(func_ov004_021d6330(&base->opponent)>=0) { base->recordsChanged=1; func_ov004_021d637c(&base->opponent); }
  break;
 case 6:
  func_02012420(!func_02046a58(),msg.payload);
  func_ov004_021d6608(7);
  break;
 case 7:
  func_02012420(!func_02046a58(),msg.payload);
  msg.type=8;
  *(unsigned short *)(msg.payload)=data_02103fcc.saved=(unsigned short)data_02103fcc.current;
  func_02034838(3,&msg,4);
  break;
 case 8:
  data_02103fcc.saved=*(unsigned short *)(msg.payload);
  msg.type=9;
  func_02034838(3,&msg,2);
 case 9:
  if(base->screen==1 || func_ov004_021c9cbc()) base->unk78=1;
  else { base->nextScreen=2; base->unk220=1; }
  break;
 }
 return 1;
}
