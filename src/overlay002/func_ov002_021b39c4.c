typedef unsigned short u16;
typedef unsigned char u8;
typedef unsigned int u32;
struct Node { u16 val; u16 kind:4; u16 rest:12; u16 unused; u16 next; };
struct Card { unsigned id:13; unsigned rest:19; };
struct Entry { struct Card card; char pad[4]; u16 h; char pad2[6]; u32 flags; };
struct Player { char pad[48]; struct Entry cards[5]; char tail[2004]; };
extern struct Player data_ov002_022cf16c[];
extern char data_ov002_022cf1a6[];
extern struct Node data_ov002_022d0650[];
extern int func_0202e340(int unused0);
u16 func_ov002_021b39c4(int a, int b, int c) {
 u16 v=*(u16 *)(data_ov002_022cf1a6+(a&1)*0x868+b*20);
 if(v!=0) {
 do {
  struct Node *e=&data_ov002_022d0650[v];
  u16 next=e->next;
  switch(e->kind) {
  case 10: case 11: {
   int val=e->val;
   u8 lo=val;
   u8 hi=val>>8;
   if(func_0202e340(data_ov002_022cf16c[lo&1].cards[hi].card.id)) {
    if(c) {
     u32 fl=data_ov002_022cf16c[lo&1].cards[hi].flags;
     u32 h=data_ov002_022cf16c[lo&1].cards[hi].h;
     if(!((h & ~((fl>>6)&1)) & ~(((fl>>1)|(fl>>2))&1))) { v=next; continue; }
    }
    return val;
   }
   break;
  }
  }
  v=next;
 } while(v!=0);
 }
 return 0xffff;
}
