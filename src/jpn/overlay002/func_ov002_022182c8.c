typedef unsigned short u16;
typedef unsigned int u32;
typedef struct Card {
 u16 id;
 u16 side:1; u16 pad2:15;
 u16 pad3:6; u16 value:9; u16 pad4:1;
} Card;
struct Ctrl { char pad[0x5a8]; int state; int count; };
struct Global { char pad[0xd44]; int flag; };
struct Record { u32 card:13; u32 bit:1; u32 pad:8; u32 value:8; u32 pad2:2; };
extern struct Ctrl data_ov002_022ce1a8;
extern struct Global data_ov002_022d008c;
extern int data_ov002_022cd664[];
extern char data_ov002_022cf08c[];
extern int func_ov002_021ae3dc(int self, int idx);
extern int func_ov002_021ba1b4(int player, int arg1);
extern int func_ov002_021bc538(int arg0);
extern int func_ov002_021c9d10(int arg);
extern int func_ov002_021ca1d8(int a);
extern int func_ov002_021df728(Card *card, int side, int amount);
extern void func_ov002_021e050c(int side, int amount);
extern int func_ov002_021e277c(int arg0);
extern void func_ov002_021e2a4c(int unused0);
extern void func_ov002_021e2b6c(int unused0);
extern int func_ov002_022535a4(int ctx, int card_id, int arg2);
extern void func_ov002_0227ab74(int a, struct Record *b, int c, int d, u32 e);
int func_ov002_022182c8(Card *card) {
 switch (data_ov002_022ce1a8.state) {
 case 0x80:
  switch(card->id) {
  case 0x1339: func_ov002_021df728(card,1-card->side,500); break;
  case 0x133a: func_ov002_021e050c(card->side,1000); break;
  }
  return 0x7f;
 case 0x7f:
  data_ov002_022ce1a8.count=0;
  if(func_ov002_021bc538(card->side)==0) return 0;
  if(func_ov002_021ca1d8(card->side)==0) return 0;
  if(card->id==0x133a || card->id==0x136a) {
   if(func_ov002_021c9d10(card->side)==0) return 0;
  }
  if(func_ov002_022535a4(card->side,card->id,0)==0) return 0;
 case 0x7e:
  if(func_ov002_021bc538(card->side)==0 || func_ov002_022535a4(card->side,card->id,0)==0) return 0x64;
  if(card->id==0x136a && data_ov002_022ce1a8.count!=0) return 0x64;
  if(data_ov002_022cd664[card->side]==1) data_ov002_022d008c.flag=1;
  else {
   switch(card->id) {
   case 0x1339: func_ov002_021ae3dc(0x35,card->value); break;
   case 0x133a: case 0x136a: func_ov002_021ae3dc(0x34,card->value); break;
   }
  }
  return 0x7d;
 case 0x7d:
  if(data_ov002_022d008c.flag==0) return 0x64;
  if(data_ov002_022ce1a8.count++==0) func_ov002_021e2a4c(data_ov002_022ce1a8.count);
  switch(card->id) {
  case 0x1339: {
   int side=card->side;
   int index=func_ov002_021ba1b4(side,card->id);
   func_ov002_0227ab74(side,(struct Record *)(data_ov002_022cf08c+(side&1)*0x868+0x260)+index,1,0,0);
   break;
  }
  case 0x133a: case 0x136a: {
   int side=card->side;
   int index=func_ov002_021ba1b4(side,card->id);
   func_ov002_0227ab74(side,(struct Record *)(data_ov002_022cf08c+(side&1)*0x868+0x260)+index,0,1,0);
   break;
  }
  }
  return 0x7e;
 case 0x64:
  func_ov002_021e277c(card->side);
  if(data_ov002_022ce1a8.count!=0) func_ov002_021e2b6c(data_ov002_022ce1a8.count);
  return 0;
 default: return 0;
 }
}

