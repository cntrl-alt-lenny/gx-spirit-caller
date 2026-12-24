typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef struct S { int side,slot,mode,index,id,f14,f18,attack,defense,f24,f28,special,disabled,f34; } S;
typedef struct { u32 id:13,side:1,unused:8,index:8,rest:2; u32 tail[4]; } Obj;
struct Card { unsigned id:13,side:1,gap:8,index:8,rest:2; u32 f4; u16 active,link; u32 fc,flags; };
struct Player { char pad[48]; struct Card cards[10]; char tail[1904]; };
struct Globals { int f0,other,busy; char pad[16]; int slot,otherSlot,damage; char gap[156]; struct Card a; struct Card b; };
struct State { char pad[0xcec]; int side; char gap[64]; int step; };
struct Request { u16 id; u16 side:1,rest:15; int fields[5]; };
struct Node { u16 pair; u16 kind:4,rest:12; u16 pad,next; };
struct Event { unsigned low:9,side:1,index:4,mode:1,flagA:1,flagB:1,set:1,other:1,type:4,rest:9; };
extern S data_ov002_022cd340[];
extern struct Globals data_ov002_022cd314;
extern Obj data_ov002_022cd3d8, data_ov002_022cd3ec;
extern struct Player data_ov002_022cf08c[];
extern char data_ov002_022cf0c4[],data_ov002_022cf0c6[];
extern struct State data_ov002_022d008c;
extern struct Node data_ov002_022d0570[];
extern int func_0202e1e0(int);
extern int func_0202e2a4(int);
extern int func_ov002_021b3dec(int,int,int);
extern int func_ov002_021b3e2c(int,int,int);
extern int func_ov002_021b3ef8(int,int,int,int);
extern int func_ov002_021b9af4(int,int);
extern int func_ov002_021bacd0(S *);
extern int func_ov002_021baf88(int);
extern int func_ov002_021bb82c(int player, int id);
extern int func_ov002_021bd77c(int,int);
extern int func_ov002_021ca4dc(int);
extern void func_ov002_021d58dc(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
extern int func_ov002_021d9054(int,int,int);
extern int func_ov002_021de390(int,int,int,int);
extern void func_ov002_021dec9c(Obj *,u32);
typedef struct Request Card021c1e44;
extern int func_ov002_021deda4(Card021c1e44 *,int);
extern void func_ov002_021df53c(int,int,int);
extern void func_ov002_021df5e4(int,int);
/* The definition types the first parameter void *; this caller passes a player number. */
extern void func_ov002_021e267c(int,int,int,int);
extern int func_ov002_021e277c(int);
/* The original passes no argument; definitions have one unused argument. */
extern void func_ov002_021e2a4c();
extern void func_ov002_021e2b6c();
extern int func_ov002_021e2fc4(int,int,int);
extern int func_ov002_02254fd0(int);
#define ACTIVE(c) (((c).active & ~(((c).flags>>6)&1)) & ~((((c).flags>>1)|((c).flags>>2))&1))
#define CODE(w) ((w).index*2+(w).side)
#define HALF(sym,off,i) (*(u16 *)((sym)+(off)+(i)*20))
int func_ov002_0225ed60(int side) {
 int mask,i;
 int other=data_ov002_022cd314.other;
 S *a;
 S *b;
 Obj *oa,*ob;
 int aliveA,aliveB,activeA,activeB;
 int offsetA,offsetB;
 int inverse=1-side;
 a=&data_ov002_022cd340[side];
 b=&data_ov002_022cd340[inverse];
 switch(a->special) {
 default: oa=&data_ov002_022cd3d8; break;
 case 0: oa=(Obj *)&data_ov002_022cf08c[side&1].cards[a->slot]; break;
 }
 if(b->special) ob=&data_ov002_022cd3ec;
 else ob=(Obj *)&data_ov002_022cf08c[other&1].cards[b->slot];
 aliveA=0;
 if(!a->disabled && a->special && data_ov002_022cd314.a.id) aliveA=1;
 aliveB=0;
 if(!b->disabled && b->special && data_ov002_022cd314.b.id) aliveB=1;
 activeA=0;
 offsetA=(side&1)*0x868;
 if(a->index==CODE(data_ov002_022cf08c[side&1].cards[a->slot])) {if(HALF(data_ov002_022cf0c4,offsetA,a->slot)!=0) activeA=1;}
 activeB=0;
 offsetB=(other&1)*0x868;
 if(b->index==CODE(data_ov002_022cf08c[other&1].cards[b->slot])) {if(HALF(data_ov002_022cf0c4,offsetB,b->slot)!=0) activeB=1;}
 if(data_ov002_022cd314.busy) return 1;
 switch(data_ov002_022d008c.step) {
 case 0:
 if(func_ov002_021bacd0(a)) {
 switch(a->id) {
 case 0x13a4: if(func_ov002_02254fd0(side)) a->disabled=1; break;
 case 0x147a: if(!func_ov002_021bb82c(side,0x146f)) a->disabled=1; break;
 } }
 if(func_ov002_021bacd0(b)) {
 switch(b->id) {
 case 0x13a4: if(func_ov002_02254fd0(other)) b->disabled=1; break;
 case 0x147a: if(!func_ov002_021bb82c(other,0x146f)) b->disabled=1; break;
 } }
 data_ov002_022d008c.step++; return 0;
 case 1:
 if(aliveA && !func_ov002_021bd77c(a->id,a->index)&& !func_ov002_021b3ef8(data_ov002_022d008c.side,11,0x15ff,a->index)) {
 switch(a->id) {
 case 0x1836: func_ov002_021e267c(side,(u16)a->id,1,(u16)a->index); break;
 }
 }
 if(aliveA) {
 switch(b->id) {
 case 0x12a0: if(activeB) func_ov002_021d58dc(other,data_ov002_022cd314.otherSlot,(u16)b->id,1,0); break;
 case 0x12a6: if(activeB && func_0202e1e0(a->id)) func_ov002_021d58dc(other,data_ov002_022cd314.otherSlot,0x12a6,2,(u16)(other+a->index*2)); break;
 case 0x1415: if(func_ov002_021bacd0(b)) func_ov002_021e267c(other,0x1415,1,(u16)(oa->index*2+oa->side)); break;
 case 0x147d: if(activeB && func_ov002_021bacd0(b)) { func_ov002_021df53c(other,data_ov002_022cd314.otherSlot,b->index); func_ov002_021d58dc(other,data_ov002_022cd314.otherSlot,(u16)b->id,3,0); } break;
 case 0x1529: if(func_ov002_021b9af4(other,data_ov002_022cd314.otherSlot)<2) {func_ov002_021df53c(other,data_ov002_022cd314.otherSlot,b->index); func_ov002_021d9054(other,data_ov002_022cd314.otherSlot,1);} break;
 case 0x17d2: case 0x17d3: case 0x17d7: case 0x17d8: case 0x17da: if(activeB) func_ov002_021d58dc(other,data_ov002_022cd314.otherSlot,0x17d2,2,0); break;
 case 0x1adc: if(activeB) func_ov002_021d58dc(other,data_ov002_022cd314.otherSlot,0x17d2,(u16)(((u8)((data_ov002_022d008c.side==other)+1)<<4)|2),0); break;
 case 0x1add: if(activeB && a->f34) func_ov002_021d58dc(other,data_ov002_022cd314.otherSlot,0x17d2,(u16)(((u8)((data_ov002_022d008c.side==other)+1)<<4)|2),0); break;
 } }
 if(aliveB && !func_ov002_021bd77c(b->id,b->index) && !func_ov002_021b3ef8(data_ov002_022d008c.side,11,0x15ff,b->index)) {
 switch(b->id) {
 case 0x1836: if(!data_ov002_022cd314.damage) func_ov002_021e267c(other,(u16)b->id,1,(u16)b->index); break;
 }
 }
 if(aliveB) {
 switch(a->id) {
 case 0x12a0: if(activeA) func_ov002_021d58dc(side,data_ov002_022cd314.slot,(u16)a->id,1,0); break;
 case 0x12a6: if(activeA && func_0202e1e0(b->id)) func_ov002_021d58dc(side,data_ov002_022cd314.slot,0x12a6,2,(u16)(side+b->index*2)); break;
 case 0x1415: if(func_ov002_021bacd0(a)) func_ov002_021e267c(side,0x1415,1,(u16)(ob->index*2+ob->side)); break;
 case 0x147d: if(activeA && func_ov002_021bacd0(a)) { func_ov002_021df53c(side,data_ov002_022cd314.slot,a->index); func_ov002_021d58dc(side,data_ov002_022cd314.slot,(u16)a->id,3,0); } break;
 case 0x1529: if(func_ov002_021b9af4(side,data_ov002_022cd314.slot)<2) {func_ov002_021df53c(side,data_ov002_022cd314.slot,a->index); func_ov002_021d9054(side,data_ov002_022cd314.slot,1);} break;
 case 0x17d2: case 0x17d3: case 0x17d7: case 0x17d8: case 0x17da: if(activeA) func_ov002_021d58dc(side,data_ov002_022cd314.slot,0x17d2,2,0); break;
 case 0x1adc: if(activeA) func_ov002_021d58dc(side,data_ov002_022cd314.slot,0x17d2,(u16)(((u8)((data_ov002_022d008c.side==side)+1)<<4)|2),0); break;
 case 0x1add: if(activeA && b->f34) func_ov002_021d58dc(side,data_ov002_022cd314.slot,0x17d2,(u16)(((u8)((data_ov002_022d008c.side==side)+1)<<4)|2),0); break;
 } }
 data_ov002_022d008c.step++; return 0;
 case 2: {
 func_ov002_021e2a4c();
 mask=0;
 if(a->disabled) {
 if(a->special) {struct Request req = {0}; req.side=(u16)side; func_ov002_021deda4(&req,0);}
 else func_ov002_021de390(side,a->slot,0,0);
 } else if(aliveA) {
 struct Event event = {0}; int notify;
 event.low=a->index; event.other=other; event.side=side; event.index=a->slot; event.set=1;event.mode=a->mode;event.flagA=1;event.flagB=1;event.type=14;
 if(func_0202e2a4(a->id) || (a->id==0x16f8 && func_ov002_021bacd0(a)) || !func_ov002_021ca4dc(a->index)) event.type=15;
 if(func_ov002_021bacd0(b)) {switch(b->id) {
 case 0x16f8: event.type=15;break;
 case 0x147a:case 0x14b7:if(activeB) event.type=15;break;
 case 0x15d9:case 0x18e6:if(func_ov002_021b3ef8(other,11,b->id,b->index))event.type=15;break;
 case 0x1ade:if(activeB && func_ov002_021b3dec(other,data_ov002_022cd314.otherSlot,b->id))event.type=15;break;
 } }
 if(!func_0202e2a4(a->id) && func_ov002_021baf88(0x1797)) {event.type=13;mask|=1<<(event.low&1);}
 func_ov002_021dec9c(oa,*(u32 *)&event);
 notify=0;
 switch(b->id) {
 case 0x147a:
 case 0x1520:
 case 0x1592:
 case 0x158f:
 case 0x164d:
 case 0x16c5:
 case 0x1704:
 case 0x170b:
 case 0x172a:
 case 0x172b:
 case 0x174a:
 case 0x174b:
 case 0x1791:
 case 0x1792:
 case 0x18ae:
 case 0x18c8:
 case 0x193b:
 case 0x1943:
 case 0x194f:
 case 0x1987:
 case 0x19a4:
 case 0x19d3:
 case 0x1a23:
 notify=activeB;break;
 case 0x15dc:
 case 0x16c6:
 case 0x17c7:
 case 0x17c8:
 case 0x1a1c:
 case 0x1aad:
 case 0x1ab0:
 case 0x1b2d:
 case 0x1b7f:
 notify=1;break;
 case 0x1a95:if(activeB && event.type==14 && func_ov002_021bacd0(b) && func_ov002_021b3e2c(side,a->slot,0x1a90)) func_ov002_021d58dc(other,b->slot,(u16)b->id,2,(u16)a->index);break;
 }
 if(notify) func_ov002_021e2fc4((((u32)b->side<<31)&0x80000000)|0x2c200000|((b->slot<<16)&0x1f0000)|(u16)b->id,(u16)b->index,*(u32 *)&event);
 if(activeB) {
 u16 link=HALF(data_ov002_022cf0c6,offsetB,data_ov002_022cd314.otherSlot);
 if(link) {do {
 struct Node *node=&data_ov002_022d0570[link];
 int kind=node->kind;
 link=node->next;
 switch(kind) { case 10: case 11: {
 int player=(u8)node->pair;
 int index=(u8)(node->pair>>8);
 int id=data_ov002_022cf08c[player&1].cards[index].id;
 struct Player *p=&data_ov002_022cf08c[player&1];
 if(ACTIVE(p->cards[index])) {
 int use=0;
 switch(id) {
 case 0x15d1: use=(side!=player && !func_ov002_021b3dec(player,index,0x15b3));break;
 case 0x15d5: use=(kind==11 && !func_ov002_021b3dec(player,index,0x15b3));break;
 case 0x18d0:case 0x1a69:use=(side!=player && event.type==14);break;
 case 0x197c:use=1;break;
 }
 if(use) {
 func_ov002_021e2fc4((((u32)player<<31)&0x80000000)|0x2c200000|((index<<16)&0x1f0000)|(u16)p->cards[index].id,(u16)CODE(p->cards[index]),*(u32 *)&event);
 }
 } } } } while(link); } }
 }
 if(b->disabled) {
 if(b->special) {struct Request req = {0}; req.side=(u16)other; func_ov002_021deda4(&req,1);}
 else func_ov002_021de390(other,b->slot,0,0);
 } else if(aliveB) {
 struct Event event = {0}; int notify;
 event.low=b->index; event.other=side; event.side=other; event.index=b->slot; event.set=1;event.mode=b->mode;event.flagA=1;event.flagB=1;event.type=14;
 if(func_0202e2a4(b->id) || (b->id==0x16f8 && func_ov002_021bacd0(b)) || !func_ov002_021ca4dc(b->index)) event.type=15;
 if(func_ov002_021bacd0(a)) {switch(a->id) {
 case 0x16f8: event.type=15;break;
 case 0x147a:case 0x14b7:if(activeA) event.type=15;break;
 case 0x15d9:case 0x18e6:if(func_ov002_021b3ef8(side,11,a->id,a->index))event.type=15;break;
 case 0x1ade:if(activeA && func_ov002_021b3dec(side,data_ov002_022cd314.slot,a->id))event.type=15;break;
 } }
 if(!func_0202e2a4(b->id) && func_ov002_021baf88(0x1797)) {event.type=13;mask|=1<<(event.low&1);}
 notify=0;
 switch(a->id) {
 case 0x147a:
 case 0x1520:
 case 0x1592:
 case 0x158f:
 case 0x1641:
 case 0x164d:
 case 0x16c5:
 case 0x1704:
 case 0x170b:
 case 0x172a:
 case 0x172b:
 case 0x174a:
 case 0x174b:
 case 0x178d:
 case 0x1791:
 case 0x1792:
 case 0x18ae:
 case 0x18c8:
 case 0x193b:
 case 0x1943:
 case 0x194f:
 case 0x1987:
 case 0x19a4:
 case 0x19d3:
 case 0x1a23:
 notify=activeA;break;
 case 0x15dc:
 case 0x16c6:
 case 0x17c7:
 case 0x17c8:
 case 0x1a1c:
 case 0x1aad:
 case 0x1ab0:
 case 0x1b2d:
 case 0x1b7f:
 notify=1;break;
 case 0x1a95:if(activeA && event.type==14 && func_ov002_021bacd0(a) && func_ov002_021b3e2c(other,b->slot,0x1a90)) func_ov002_021d58dc(side,a->slot,(u16)a->id,2,(u16)b->index);break;
 }
 if(notify) func_ov002_021e2fc4((((u32)a->side<<31)&0x80000000)|0x2c200000|((a->slot<<16)&0x1f0000)|(u16)a->id,(u16)a->index,*(u32 *)&event);
 if(activeA) {
 u16 link=HALF(data_ov002_022cf0c6,offsetA,data_ov002_022cd314.slot);
 if(link) {do {
 struct Node *node=&data_ov002_022d0570[link];
 int kind=node->kind;
 link=node->next;
 switch(kind) { case 10: case 11: {
 u8 player=(u8)node->pair;
 u8 index=(u8)(node->pair>>8);
 struct Card *card=(struct Card *)((char *)(&data_ov002_022cf08c[player&1])+index*20+0x30);
 int id=card->id;
 if(card->active & ~((card->flags>>6)&1) & ~(((card->flags>>1)|(card->flags>>2))&1)) {
 int use=0;
 switch(id) {
 case 0x15d1: use=(other!=player && !func_ov002_021b3dec(player,index,0x15b3));break;
 case 0x15d5: use=(kind==11 && !func_ov002_021b3dec(player,index,0x15b3));break;
 case 0x18d0:case 0x1a69:use=(other!=player && event.type==14);break;
 case 0x197c:use=1;break;
 case 0x19d8: if(b->f28>=5)func_ov002_021d58dc(player,index,(u16)id,1,0);break;
 }
 if(use) {
 card=(struct Card *)((char *)data_ov002_022cf08c[player&1].cards+index*20);
 func_ov002_021e2fc4((((u32)player<<31)&0x80000000)|0x2c200000|((index<<16)&0x1f0000)|(u16)card->id,(u16)(card->index*2+card->side),*(u32 *)&event);
 }
 } } } } while(link); } }
 func_ov002_021dec9c(ob,*(u32 *)&event);
 }
 {for(i=0;i<2;i++) {int player=data_ov002_022d008c.side^i; int j; struct Card *card=&data_ov002_022cf08c[player&1].cards[5];for(j=5;j<10;card++,j++) if(card->id && func_ov002_021b3dec(player,j,0x15b3))func_ov002_021de390(player,j,0,card->id);}}
 if(activeA && a->attack<b->defense && b->mode && func_ov002_021bacd0(b)) {
 int yes=0;
 switch(b->id) {case 0x152c:yes=data_ov002_022cd314.damage>0;break;case 0x1658:case 0x1751:yes=side!=other;break;case 0x16b7:yes=1;break;}
 if(yes) {func_ov002_021df53c(other,data_ov002_022cd314.otherSlot,b->index);func_ov002_021de390(side,data_ov002_022cd314.slot,1,b->id);}
 }
 if(activeA && func_ov002_021b3dec(side,data_ov002_022cd314.slot,0x1493)) {func_ov002_021df5e4(inverse,0x1493);func_ov002_021de390(side,data_ov002_022cd314.slot,1,0x1493);}
 if(activeA && func_ov002_021b3dec(side,data_ov002_022cd314.slot,0x162e)) {func_ov002_021df5e4(inverse,0x162e);func_ov002_021de390(side,data_ov002_022cd314.slot,1,0x162e);}
 if(activeA && func_ov002_021b3dec(side,data_ov002_022cd314.slot,0x1883)) {func_ov002_021df5e4(inverse,0x1883);func_ov002_021de390(side,data_ov002_022cd314.slot,1,0x1883);}
 if(func_ov002_021b3dec(other,data_ov002_022cd314.otherSlot,0x1140) && activeB) {func_ov002_021df53c(side,data_ov002_022cd314.slot,a->index);func_ov002_021de390(other,data_ov002_022cd314.otherSlot,1,a->id);}
 if(mask) {if(mask&(1<<side))func_ov002_021e277c(side);if(mask&(1<<other))func_ov002_021e277c(other);}
 func_ov002_021e2b6c();data_ov002_022d008c.step++;return 0;
 }
 }
 return 1;
}
