#include "../game/ov002_selection.h"

extern u16 data_ov002_022cd230[];
extern unsigned int func_0202b824(int id);
extern int func_0202ea74(int id);
extern int func_0202effc(int x);
extern int func_ov002_021bc1a8(int player,int idx);
extern int func_ov002_021bc5e4(int arg0);
extern void func_ov002_021e349c(int arg0,int arg1);
extern void func_ov002_0227a990(int a,int b,int c,int d,int e);
extern void func_ov002_0227acdc(int a,int b,int c,int d,int e);
extern void func_ov002_0229acd0(int a,int b,int c,int d);
extern int func_ov002_022719c4(void);
extern int func_ov002_02272324(void);
extern int func_ov002_022725c4(void);
extern int func_ov002_02272934(void);
extern int func_ov002_02272aa8(void);
extern int func_ov002_02272c40(void);
extern int func_ov002_02272d94(void);
extern int func_ov002_02272fac(void);
extern int func_ov002_02273128(void);
extern int func_ov002_0227323c(void);
/* This caller consumes r0 from the tail call, despite the existing void definition. */
extern int func_ov002_02273410();
extern int func_ov002_0227343c(void);
extern int func_ov002_022736ec(void);
extern int func_ov002_022739e4(void);
extern int func_ov002_02273a2c(void);
extern int func_ov002_02273a64(void);
extern int func_ov002_02273aa4(void);
extern int func_ov002_02273bb4(void);
extern int func_ov002_02273c84(void);
extern int func_ov002_022741ec(void);
extern int func_ov002_02274364(void);
extern int func_ov002_02274500(void);
extern int func_ov002_02274790(void);
extern int func_ov002_02274ad0(void);
extern int func_ov002_022751c8(void);
extern int func_ov002_02275580(void);
extern int func_ov002_02275b38(void);
int func_ov002_02275dcc(void) {
 int result;
 int i;
 int player;
 int slot;
 switch (data_ov002_022cd220.card) {
 case 0xfde:
 case 0xfdf:
 case 0xfe9:
  result = func_ov002_02272aa8(); break;
 case 0x111c:
  result = func_ov002_0227323c(); break;
 case 0x112e:
 case 0x128c:
 case 0x1758:
 case 0x176c:
 case 0x17c2:
 case 0x1894:
 case 0x18b9:
 case 0x18e8:
 case 0x1982:
 case 0x198c:
 case 0x19f0:
 case 0x19f7:
 case 0x19f8:
  result = func_ov002_02272c40(); break;
 case 0x1299:
 case 0x164c:
 case 0x18f6:
 case 0x18f9:
  result = func_ov002_022739e4(); break;
 case 0x19aa:
  result = func_ov002_02273a2c(); break;
 case 0x138a:
  result = func_ov002_0227343c(); break;
 case 0x13e9:
  result = func_ov002_022736ec(); break;
 case 0x1466:
 case 0x1483:
 case 0x1484:
 case 0x1485:
 case 0x1486:
 case 0x1487:
 case 0x16c5:
 case 0x16c6:
 case 0x16c7:
 case 0x16c8:
 case 0x16c9:
 case 0x16cb:
 case 0x16e4:
 case 0x18b4:
 case 0x19ca:
  result = func_ov002_02273c84(); break;
 case 0x147b:
 case 0x1838:
 case 0x1a20:
  result = func_ov002_022741ec(); break;
 case 0x1864:
 case 0x1a21:
 case 0x1a96:
 case 0x1b2d:
  result = func_ov002_02274364(); break;
 case 0x1578:
  result = func_ov002_02274500(); break;
 case 0x1a92:
  result = func_ov002_02274790(); break;
 case 0x15b1:
 case 0x15b4:
 case 0x15f9:
 case 0x15fa:
 case 0x1953:
 case 0x1954:
 case 0x1a6d:
 case 0x1a6e:
 case 0x1a6f:
 case 0x1b4c:
 case 0x1b4d:
 case 0x1b4e:
  result = func_ov002_02274ad0(); break;
 case 0x13b5:
 case 0x154b:
  result = func_ov002_022751c8(); break;
 case 0x17c6:
 case 0x19a5:
 case 0x1a65:
  result = func_ov002_02272d94(); break;
 case 0x17c7:
 case 0x17c8:
  result = func_ov002_02273a64(); break;
 case 0x19a6:
  result = func_ov002_02272fac(); break;
 case 0x1895:
  result = func_ov002_02273128(); break;
 case 0x1806:
  result = func_ov002_02273aa4(); break;
 case 0x194c:
  result = func_ov002_02273bb4(); break;
 case 0x196b:
 case 0x196c:
 case 0x196d:
 case 0x196e:
  result = func_ov002_02275580(); break;
 case 0x19a3:
 case 0x19a4:
 case 0x19c8:
  result = func_ov002_02275b38(); break;
 case 0x1386:
 case 0x1387:
 case 0x1388:
 case 0x16ec:
 case 0x1725:
 case 0x1729:
 case 0x1905:
 case 0x1985:
 case 0x1986:
 case 0x1b2e:
 case 0x1b2f:
  result = func_ov002_02273410(); break;
 default:
  if (func_0202ea74(data_ov002_022cd220.card)) result=func_ov002_02272324();
  else if (func_0202effc(data_ov002_022cd220.card)) result=func_ov002_022725c4();
  else if (func_0202b824(data_ov002_022cd220.card)==9) result=func_ov002_02272934();
  else result=func_ov002_022719c4();
  break;
 }
 if(result<0) {
  data_ov002_022cd220.flag3=1;
  func_ov002_0229acd0(0x29,0,0,0);
  return 1;
 }
 if(result==1) {
  int special=1;
  if(data_ov002_022cd220.savedCard!=0x1578 && data_ov002_022cd220.savedCard!=0x1a92) special=0;
  player=special ^ data_ov002_022cd220.player;
  slot=func_ov002_021bc5e4(player);
  for(i=0;i<data_ov002_022cd220.count;i++) {
   if(player==(unsigned char)data_ov002_022cd220.list[i] && func_ov002_021bc1a8(player,(unsigned char)(data_ov002_022cd220.list[i]>>8))) {
    slot=(unsigned char)(data_ov002_022cd230[i]>>8);
    break;
   }
  }
  if(slot<0) func_ov002_0229acd0(0x29,0,0,0);
  else if(data_ov002_022cd220.flag1) func_ov002_0227acdc(data_ov002_022cd220.player,data_ov002_022cd220.index,slot,data_ov002_022cd220.mode,data_ov002_022cd220.count);
  else func_ov002_0227a990(data_ov002_022cd220.player,data_ov002_022cd220.index,slot,data_ov002_022cd220.count,data_ov002_022cd220.mode==0);
  if(data_ov002_022cd220.card==0x1488 && data_ov002_022cd220.flag1) {
   u32 packed;
   int value=func_ov002_021bc5e4(data_ov002_022cd220.player);
   packed=((data_ov002_022cd220.player<<31) & 0x80000000) | 0x200000 | ((value<<16) & 0x1f0000) | (u16)data_ov002_022cd220.card;
   func_ov002_021e349c(packed,(u16)data_ov002_022cd220.index);
  }
  return 1;
 }
 return 0;
}
