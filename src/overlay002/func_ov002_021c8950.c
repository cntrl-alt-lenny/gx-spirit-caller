typedef unsigned short u16;
typedef unsigned char u8;
struct Card { unsigned id:13; unsigned rest:19; };
struct Entry { struct Card card; u16 priority; u16 pad; u16 active; u16 node; int value; unsigned flags; };
struct View { char pad[48]; struct Entry first; char gap[80]; struct Entry back; };
struct Player { char pad[48]; struct Entry cards[5]; struct Entry back[5]; char tail[1904]; };
struct Node { u16 key; u16 kind:4; u16 rest:12; u16 value; u16 next; };
extern struct Player data_ov002_022cf16c[];
extern char data_ov002_022cf1a4[];
extern char data_ov002_022cf1a6[];
extern struct Node data_ov002_022d0650[];
extern unsigned int func_0202b878(int id);
extern int func_ov002_021c1ad0(int self, int idx);
extern int func_ov002_021c1d4c(int self, int idx);
extern int func_ov002_021b3618(int player, int idx);
extern int func_ov002_021baca8(int a0,int a1,int a2);
extern int func_ov002_021b3fd8(int arg0,int arg1,int arg2,int arg3);
/* The original sets only r0 and r1 for this four-parameter thunk. */
extern int func_ov002_021c8940();
int func_ov002_021c8950(int player,int slot,int exclude) {
 int i,side;
 int max,result;
 int off=(player&1)*0x868;
 int index=slot*20;
 max=0;
 int id=data_ov002_022cf16c[player&1].cards[slot].card.id;
 int mask=func_ov002_021c1ad0(player,slot);
 int mask2=func_ov002_021c1d4c(player,slot);

 int blocked;
 struct View *p;

 if(id==0) return 0;
 result=func_0202b878(id);
 if(slot>=5) return (u16)result;
 if(*(u16 *)(data_ov002_022cf1a4+off+index)==0) return (u16)result;
 if(id==0x19ed) {
  int pair=func_ov002_021b3618(player,slot);
  if(pair!=0xffff) return func_ov002_021c8940((u8)pair,(u8)((u16)pair>>8));
 }
 for(side=0;side<2;side++) {
  p=(struct View *)&data_ov002_022cf16c[side&1];
  i=0;
  blocked=mask2 & ((player!=side)+1);
  for(;i<5;i++) {
   if(func_ov002_021baca8(side,i,0x12a1) && func_ov002_021b3fd8(side,i,0x12a1,player)) {
    if(p->first.priority>max && exclude!=p->first.priority) {max=p->first.priority;result=10;}
   }
   if(blocked<=0 && func_ov002_021baca8(side,i+5,0x1357)) {
    if(p->back.priority>max && exclude!=p->back.priority && p->back.value!=0) {max=p->back.priority;result=p->back.value;}
   }
   p=(struct View *)((char *)p+20);
  }
 }
 side=*(u16 *)(data_ov002_022cf1a6+off+index);
 if(side) do {
  struct Node *n=&data_ov002_022d0650[side];
  int key=n->key;
  int kind=n->kind;
  int owner=(u8)key;
  int pos=(u8)(key>>8);
  side=n->next;
  switch(kind) {
  case 1: case 2: case 3: case 4:
   switch(key) { case 0x15ae: if(n->value>max) {max=n->value;result=1;} break; }
   break;
  case 5:
   switch(key) {
   case 0x1602: case 0x1608:
    if(max==0) {
     result=(u8)(n->value>>8);
     side=data_ov002_022d0650[data_ov002_022d0650[side].next].next;
    }
    break;
   case 0x1472:
    if(max==0) switch(id) {
    case 0x1472:result=20;break;
    case 0x1636:result=14;break;
    case 0x172f:result=2;break;
    case 0x1809:case 0x1aca:result=7;break;
    }
    break;
   }
   break;
  case 10: {
   struct View *q;
   q=(struct View *)((char *)&data_ov002_022cf16c[owner&1]+pos*20);
   {
    int other=q->first.card.id;
    if(other && ((q->first.active & ~((q->first.flags>>6)&1)) & ~(((q->first.flags>>1)|(q->first.flags>>2))&1)) && q->first.priority>max && exclude!=q->first.priority) {
     switch(func_0202b878(other)) {
     case 0x17:
      if((mask2 & ((player!=owner)+1))<=0) break;
      continue;
     default:
      if((mask & ((player!=owner)+1))>0) continue;
      break;
     }
     if(other==0x149f) {max=q->first.priority;result=1;}
    }
   }
   break;
  }
  }
 } while(side);
 return (u16)result;
}
