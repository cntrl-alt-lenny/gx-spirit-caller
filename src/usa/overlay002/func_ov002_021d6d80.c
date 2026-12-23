typedef unsigned short u16;
typedef unsigned int u32;
struct Node { u16 pair:16; u16 kind:4; u16 rest:12; u16 pad; u16 next; };
struct Card { u32 id:13; u32 flag:1; u32 pad:8; u32 value:8; u32 pad2:2; char rest[16]; };
struct Player { char pad[48]; struct Card cards[5]; char tail[2004]; };
extern char data_ov002_022cf08c[];
extern char data_ov002_022cf0c4[];
extern char data_ov002_022cf0c6[];
extern char data_ov002_022cf0c8[];
extern struct Node data_ov002_022d0570[];
extern int func_ov002_021b9dec(int player,int idx);
extern int func_ov002_021d9054(int arg0,int arg1,int arg2);
extern int func_ov002_021d8fd0(int flag,int arg1,int arg2);
extern int func_ov002_021e2fc4(int arg0,int arg1,int arg2);
void func_ov002_021d6d80(int a,int b) {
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
 if(*(u16 *)(data_ov002_022cf0c4+off+roff)==0) return;
 current=*(u16 *)(data_ov002_022cf0c6+off+roff);
 while(current!=0) {
  int pair=data_ov002_022d0570[current].pair;
  int lo=pair&255;
  int kind=data_ov002_022d0570[current].kind;
  int hi=(pair>>8)&255;
  current=data_ov002_022d0570[current].next;
  if(kind==10) {
   int cardId=((struct Player *)data_ov002_022cf08c)[lo&1].cards[hi].id;
   switch(cardId) {
   case 0x149d:
    func_ov002_021d9054(lo,hi,0);
    break;
   }
  }
 }
 id=func_ov002_021b9dec(player,slot);
 if(id!=0x118a && id!=0x11c9) return;
 if(dest>=5) return;
 if(*(int *)(data_ov002_022cf0c8+off+roff)!=0) return;
 card=(struct Card *)(data_ov002_022cf08c+off+0x30+roff);
 id=func_ov002_021b9dec(player,slot);
 if(func_ov002_021e2fc4((((u32)side<<31)&0x80000000)|0x200000|((dest<<16)&0x1f0000)|(u16)id,(u16)(card->flag+(card->value<<1)),0)==0) return;
 func_ov002_021d8fd0(side,dest,1);
}
