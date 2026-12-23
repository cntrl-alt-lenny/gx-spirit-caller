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
typedef struct { u16 id; char pad[18]; } Field;
typedef struct { Field cards[107]; char pad[12]; } Fields;
typedef struct { char pad[0xcf8]; int phase; char pad2[0x84]; int error; } State;
extern Player data_ov002_022cf08c[];
extern Fields data_ov002_022cf0c4[];
extern int data_ov002_022cd65c[];
extern State data_ov002_022d008c;
extern int func_0202e1e0(int x);
extern int func_02031538(int x);
extern int func_ov002_021bd630(int a,int b);
extern int func_ov002_021bd868(int a,int b);
extern int func_ov002_021bdbb4(int a,int b);
extern int func_ov002_021bdd00(int a,int b);
extern int func_ov002_021be1f8(int a,int b,int c);
extern int func_ov002_021fc0b0(Card *self, Card *other);
extern int func_ov002_02257454(u16 id);
int func_ov002_022588d8(u16 card,int player,int slot) {
 Entry *entry = &data_ov002_022cf08c[player & 1].cards[slot];
 int result=0;
 if(slot>4) return result;
 if(player == (data_ov002_022cd65c[1]^1)) {
  if(func_0202e1e0(card) && entry->x8 && func_02031538(card)) {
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
 switch(data_ov002_022d008c.phase) {
 case 2: case 4:
  if(func_ov002_021bd630(player,slot)) {
   if(player==data_ov002_022cd65c[1]) data_ov002_022d008c.error=0x10;
  } else if(func_ov002_021bd868(player,slot)) {
   if(entry->x8) {
    if(entry->x6) result|=0x100; else result|=0x200;
   } else {
    if(!entry->x6) result|=0x200;
    if(func_ov002_021bdbb4(player,slot)) result|=0x20;
   }
  }
  break;
 case 3:
  if(!func_ov002_021bdd00(player,slot)) {
   data_ov002_022d008c.error=7;
   if(func_ov002_021be1f8(player,slot,1)) result|=1;
  } else data_ov002_022d008c.error=8;
  break;
 }
 if(data_ov002_022cf0c4[player & 1].cards[slot].id && func_0202e1e0(card) && func_ov002_02257454(card)) {
  Card q={0};
  q.id=card;
  q.side=(u16)player;
  q.zone=(u16)slot;
  q.tag=0;
  q.mode=3;
  q.index=(u16)(data_ov002_022cf08c[player & 1].cards[slot].index*2+data_ov002_022cf08c[player & 1].cards[slot].side);
  data_ov002_022d008c.error=4;
  if(func_ov002_021fc0b0(&q,0)) result|=8;
 }
 return result;
}


