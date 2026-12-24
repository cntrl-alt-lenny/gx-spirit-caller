typedef unsigned short u16;
typedef unsigned int u32;
typedef struct Card {
 u16 id;
 u16 side:1; u16 pad2:13; u16 flipped:1; u16 pad3:1;
 u16 pad4:2; u16 blocked:1; u16 pad5:13;
} Card;
extern struct { char pad[0x5a8]; int state; } data_ov002_022ce1a8;
extern int data_ov002_022cdb98[];
extern void func_ov002_021ae320(int a,int b);
extern void func_ov002_021af8f0(int player,int phase,int card,int arg);
extern int *func_ov002_021afa94(void);
extern int func_ov002_021bc538(int arg0);
extern int func_ov002_021c9d10(int arg);
extern int func_ov002_021ca1d8(int a);
extern int func_ov002_021e277c(int arg0);
extern int func_ov002_0223f5dc(Card *card);
extern int func_ov002_022535a4(int ctx,int card_id,int arg2);
extern void func_ov002_0226af64(int arg0);
struct Record;
extern void func_ov002_0227ab74(int a,struct Record *b,int c,int d,u32 e);
extern void func_ov002_0227acc8(int side, void *p, int c, int d);
int func_ov002_02217f78(Card *card) {
 int side = card->side ^ card->flipped;
 if (card->blocked) return 0;
 switch(data_ov002_022ce1a8.state) {
 case 0x80:
  if (func_ov002_021bc538(side)==0) return 0;
  if (func_ov002_021ca1d8(side)==0) return 0;
  if (card->id==0x1612) {
   if (func_ov002_021c9d10(side)==0) return 0;
  }
  if (func_ov002_022535a4(side,card->id,func_ov002_0223f5dc(card))!=0) return 0x7f;
  func_ov002_021ae320(side,0xd);
  return 0x7b;
 case 0x7f:
  switch(card->id) {
  case 0x1232: case 0x14ba: case 0x14dd: case 0x15b6: case 0x194f: case 0x1b25:
   data_ov002_022cdb98[2]=0; return 0x7c;
  }
  func_ov002_021ae320(side,0x30); return 0x7e;
 case 0x7e:
  func_ov002_021af8f0(side,6,card->id,func_ov002_0223f5dc(card));
  return 0x7c;
 case 0x7c:
  { int id=card->id;
   switch(id) {
   case 0x1232:
    func_ov002_0227acc8(side,func_ov002_021afa94(),1,(id<<16)|1); break;
   case 0x14ba: case 0x14dd: case 0x152f: case 0x1585: case 0x15b6:
   case 0x17e5: case 0x17e6: case 0x1900: case 0x194f: case 0x1a13: case 0x1a8f: case 0x1b25:
    func_ov002_0227acc8(side,func_ov002_021afa94(),1,id<<16); break;
   case 0x1612:
    func_ov002_0227ab74(side,(struct Record *)func_ov002_021afa94(),0,1,0); break;
   default:
    func_ov002_0227ab74(side,(struct Record *)func_ov002_021afa94(),1,0,0); break;
   }
  }
  return 0x78;
 case 0x7b:
  func_ov002_0226af64(1-side); return 0x78;
 case 0x78:
  func_ov002_021e277c(side); return 0x64;
 default: return 0;
 }
}

