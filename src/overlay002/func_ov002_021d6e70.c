typedef unsigned short u16;
typedef unsigned int u32;
struct Node { u16 pair:16; u16 kind:4; u16 rest:12; u16 pad; u16 next; };
struct Card { u32 id:13; u32 flag:1; u32 pad:8; u32 value:8; u32 pad2:2; char rest[16]; };
struct Player { char pad[48]; struct Card cards[5]; char tail[2004]; };
extern char data_ov002_022cf16c[];
extern char data_ov002_022cf1a4[];
extern char data_ov002_022cf1a6[];
extern char data_ov002_022cf1a8[];
extern struct Node data_ov002_022d0650[];
extern int func_ov002_021b9ecc(int player,int idx);
extern int func_ov002_021d9144(int arg0,int arg1,int arg2);
extern int func_ov002_021d90c0(int flag,int arg1,int arg2);
extern int func_ov002_021e30b4(int arg0,int arg1,int arg2);
void func_ov002_021d6e70(int a,int b) {
 int player=a&255;
 int slot=(a>>8)&255;
 int side=b&255;
 int dest=(b>>8)&255;
 int off;
 int roff;
 int current;
 int id;
 struct Card *card;
 if(player==side) return;
 off=(player&1)*0x868;
 roff=slot*20;
 if(*(u16 *)(data_ov002_022cf1a4+off+roff)==0) return;
 current=*(u16 *)(data_ov002_022cf1a6+off+roff);
 while(current!=0) {
  int pair=data_ov002_022d0650[current].pair;
  int lo=pair&255;
  int kind=data_ov002_022d0650[current].kind;
  int hi=(pair>>8)&255;
  current=data_ov002_022d0650[current].next;
  if(kind==10) {
   int cardId=((struct Player *)data_ov002_022cf16c)[lo&1].cards[hi].id;
   switch(cardId) {
   case 0x149d:
    func_ov002_021d9144(lo,hi,0);
    break;
   }
  }
 }
 id=func_ov002_021b9ecc(player,slot);
 if(id!=0x118a && id!=0x11c9) return;
 if(dest>=5) return;
 if(*(int *)(data_ov002_022cf1a8+off+roff)!=0) return;
 card=(struct Card *)(data_ov002_022cf16c+off+0x30+roff);
 id=func_ov002_021b9ecc(player,slot);
 if(func_ov002_021e30b4((((u32)side<<31)&0x80000000)|0x200000|((dest<<16)&0x1f0000)|(u16)id,(u16)(card->flag+(card->value<<1)),0)==0) return;
 func_ov002_021d90c0(side,dest,1);
}
