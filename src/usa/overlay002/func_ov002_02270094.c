#include "../game/ov002_selection.h"

typedef struct Slot { u32 id:13; u32 player:1; u32 rest:18; u32 pad; u16 active; u8 tail[10]; } Slot;
typedef struct Row { char pad[0x30]; Slot slots[10]; } Row;
extern char data_ov002_022cf08c[];
extern char data_ov002_022cf0c4[];
extern unsigned int func_0202b824(int id);
extern unsigned int func_0202b83c(int id);
extern int func_0202f4ac(int x);
extern int func_020317e4(int x);
extern int func_ov002_021b3414(int row_sel,int col_idx,int lo_want,int hi_want);
extern int func_ov002_021b9dec(int player,int idx);
extern int func_ov002_021bc1a8(int player,int idx);
extern int func_ov002_021bc538(int arg0);
extern int func_ov002_021bc64c(int a0,int a1,int a2);
extern int func_ov002_021bc7e8(int self,int player,int slot);
extern int func_ov002_021c8390(int a,int b);
extern int func_ov002_021c8860(int player, int slot);
extern int func_ov002_021c92ec(int a,int b,int bit);
int func_ov002_02270094(int player,int index,int offset) {
 int slot=index+offset;
 unsigned int id;
 int count;
 if(slot>4) return 0;
 if(data_ov002_022cd220.flag1) {
  if(func_ov002_021bc7e8(data_ov002_022cd220.player,player,slot)==0) return 0;
 } else {
  id=data_ov002_022cd220.card;
  switch(id) {
  case 0x164a: case 0x164b: case 0x164c: case 0x164d: case 0x164e: case 0x164f:
   if(data_ov002_022cd220.active) {
    int found=0;
    int pos;
    for(count=5,pos=100;count<10;count++,pos+=20) {
     int side=data_ov002_022cd220.player;
     char *row;
     row=data_ov002_022cf08c+(side&1)*0x868;
     if(func_020317e4(data_ov002_022cd220.card)==((Slot *)(row+pos+0x30))->id && *(u16 *)(pos+(row+0x38))!=0) {
      if(func_ov002_021b3414(player,slot,side,count)==0) found=1;
     }
    }
    if(!found) return 0;
   }
   break;
  case 0x16ec: case 0x1725: case 0x1729: case 0x1985: case 0x1986: case 0x1b2e: case 0x1b2f:
   if(player!=data_ov002_022cd220.player) return 0;
   {int v=func_ov002_021c8860(player,slot); if(v!=func_0202b824(id)) return 0;}
   break;
  case 0x194c:
   if(player!=data_ov002_022cd220.player) {
    if(*(u16 *)(data_ov002_022cf0c4+(player&1)*0x868+slot*20)==0) return 0;
   }
   if(func_ov002_021c8390(player,slot)<2000) return 0;
   break;
  case 0x1a40:
   if(player!=data_ov002_022cd220.player) {
    if(*(u16 *)(data_ov002_022cf0c4+(player&1)*0x868+slot*20)==0) return 0;
   }
   if(func_ov002_021c92ec(player,slot,func_0202b83c(id))==0) return 0;
   break;
  case 0x1a96:
   if(data_ov002_022cd220.savedCard==id) {
    int side=data_ov002_022cd220.player;
    if(player!=side) return 0;
    if(side==((Slot *)(data_ov002_022cf08c+(player&1)*0x868+slot*20+0x30))->player) return 0;
   }
   break;
  case 0x1b2d:
   if(data_ov002_022cd220.savedCard==id) {
    if(player!=data_ov002_022cd220.player) {
     if(*(u16 *)(data_ov002_022cf0c4+(player&1)*0x868+slot*20)==0) return 0;
    }
    if(func_0202f4ac(func_ov002_021b9dec(player,slot))==0) return 0;
   }
   break;
  }
  if(func_ov002_021bc64c(data_ov002_022cd220.player,player,slot)==0) return 0;
 }
 {
 count=data_ov002_022cd220.count;
 if(count==0) {
  if(func_ov002_021bc538(data_ov002_022cd220.player)==0) {
   if(player!=data_ov002_022cd220.player || func_ov002_021bc1a8(player,slot)==0) return 0;
  }
 } else {
  int i;
  for(i=0;i<count;i++) if((u16)((u8)player|((u8)slot<<8))==data_ov002_022cd220.list[i]) return 0;
 }
 }
 return 0x800;
}


