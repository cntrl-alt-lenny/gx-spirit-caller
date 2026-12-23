typedef unsigned short u16;
typedef unsigned int u32;
typedef struct {
 u16 id;
 u16 side:1, zone:5, tag:6, mode:2, flip:1, rest:1;
 u16 low:6, index:9, high:1;
 u16 unused;
 int a,b,c,d;
} Card;
typedef struct { u32 id:13, side:1, middle:8, index:8, high:2; u16 x4,x6,x8; char pad[10]; } Entry;
typedef struct { char pad[48]; Entry cards[5]; char tail[2004]; } Player;
typedef struct { char pad[0xcec]; int owner; int pad3[2]; int phase; char pad2[0x84]; int error; } State;
extern Player data_ov002_022cf08c[];
extern int data_ov002_022cd65c[];
extern State data_ov002_022d008c;
extern int func_0202b824(int x);
extern int func_0202b86c(int x);
extern int func_0202e1e0(int x);
extern int func_02031538(int x);
extern int func_ov002_021b3dec(int a,int b,int c);
extern int func_ov002_021bd630(int a,int b);
extern int func_ov002_021fc0b0(Card *self, Card *other);
extern int func_ov002_021fd494(int side,int slot,u16 id);
extern int func_ov002_021fd578(int side,int slot,u16 id);
extern int func_ov002_02257454(u16 id);
int func_ov002_02258c64(u16 card,int player,int slot) {
 Entry *entry = &data_ov002_022cf08c[player & 1].cards[slot];
 int result=0;
 if(func_ov002_021bd630(player,slot)) {
  if(player==data_ov002_022cd65c[1]) data_ov002_022d008c.error=0x10;
  return 0;
 }
 if(player == (data_ov002_022cd65c[1]^1)) {
  if(func_0202e1e0(card) == 0 && entry->x8 && func_02031538(card)) {
   Card q={0};
   q.id=card;
   q.side=(u16)player;
   q.flip=1;
   q.zone=(u16)slot;
   q.tag=0;
   q.mode=3;
   q.index=(u16)(data_ov002_022cf08c[player & 1].cards[slot].index*2+data_ov002_022cf08c[player & 1].cards[slot].side);
   data_ov002_022d008c.error=4;
   if(func_ov002_021fc0b0(&q,0)) result|=8;
  }
  return result;
 }
 if(entry->x8 == 0) {
  switch(func_0202b824(card)) {
  case 0x16: {
   int f = 0;
   int ph;
   data_ov002_022d008c.error=4;
   if(func_0202b86c(card)==5) f=1;
   ph = data_ov002_022d008c.phase;
   if(ph==2 || ph==4) {
    if(data_ov002_022d008c.owner == data_ov002_022cd65c[1]) f=1;
   }
   if(ph==1 && card==0x131e) f=1;
   if(f) {
    if(func_0202b86c(card)==3) data_ov002_022d008c.error=10;
    if(func_ov002_021fd578(player,slot,card)) result|=8;
   } else if(ph==3) data_ov002_022d008c.error=5;
   break;
  }
  case 0x17:
   data_ov002_022d008c.error=4;
   if(func_ov002_021fd578(player,slot,card)) result|=8;
   break;
  }
 } else {
  if(func_ov002_02257454(card)) {
   data_ov002_022d008c.error=4;
   if(func_ov002_021fd494(player,slot,card)) result|=8;
  }
 }
 if(func_0202e1e0(card) == 0) {
  if(func_ov002_021b3dec(0,0xb,0x1407)) result&=~8;
 }
 return result;
}
