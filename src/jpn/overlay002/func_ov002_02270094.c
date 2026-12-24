#include "../game/ov002_duel.h"
#include "../game/ov002_selection.h"

typedef struct Slot { u32 id:13; u32 player:1; u32 rest:18; u32 pad; u16 active; u8 tail[10]; } Slot;

extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetAttribute(int id);
extern int func_0202f4ac(int x);
extern int func_020317e4(int x);
extern int func_ov002_021b3414(int row_sel,int col_idx,int lo_want,int hi_want);
extern int Ov002_GetSlotCardId(int player,int idx);
extern int Ov002_IsZoneUsable(int player,int idx);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_CanTributeForSummon(int a0,int a1,int a2);
extern int Ov002_CanTribute(int self,int player,int slot);
extern int Ov002_GetSlotAttack(int a,int b);
extern int Ov002_GetSlotType(int player, int slot);
extern int Ov002_SlotHasAttribute(int a,int b,int bit);
int func_ov002_02270094(int player,int index,int offset) {
 int slot=index+offset;
 unsigned int id;
 int count;
 if(slot>4) return 0;
 if(data_ov002_022cd220.flag1) {
  if(Ov002_CanTribute(data_ov002_022cd220.player,player,slot)==0) return 0;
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
     row=(char *)&data_ov002_022cf08c.players[side&1];
     if(func_020317e4(data_ov002_022cd220.card)==((Slot *)(row+pos+0x30))->id && *(u16 *)(pos+(row+0x38))!=0) {
      if(func_ov002_021b3414(player,slot,side,count)==0) found=1;
     }
    }
    if(!found) return 0;
   }
   break;
  case 0x16ec: case 0x1725: case 0x1729: case 0x1985: case 0x1986: case 0x1b2e: case 0x1b2f:
   if(player!=data_ov002_022cd220.player) return 0;
   {int v=Ov002_GetSlotType(player,slot); if(v!=Card_GetType(id)) return 0;}
   break;
  case 0x194c:
   if(player!=data_ov002_022cd220.player) {
    if(data_ov002_022cf08c.players[player&1].slots[slot].active==0) return 0;
   }
   if(Ov002_GetSlotAttack(player,slot)<2000) return 0;
   break;
  case 0x1a40:
   if(player!=data_ov002_022cd220.player) {
    if(data_ov002_022cf08c.players[player&1].slots[slot].active==0) return 0;
   }
   if(Ov002_SlotHasAttribute(player,slot,Card_GetAttribute(id))==0) return 0;
   break;
  case 0x1a96:
   if(data_ov002_022cd220.savedCard==id) {
    int side=data_ov002_022cd220.player;
    if(player!=side) return 0;
    if(side==data_ov002_022cf08c.players[player&1].slots[slot].card.player) return 0;
   }
   break;
  case 0x1b2d:
   if(data_ov002_022cd220.savedCard==id) {
    if(player!=data_ov002_022cd220.player) {
     if(data_ov002_022cf08c.players[player&1].slots[slot].active==0) return 0;
    }
    if(func_0202f4ac(Ov002_GetSlotCardId(player,slot))==0) return 0;
   }
   break;
  }
  if(Ov002_CanTributeForSummon(data_ov002_022cd220.player,player,slot)==0) return 0;
 }
 {
 count=data_ov002_022cd220.count;
 if(count==0) {
  if(Ov002_CountFreeMonsterZones(data_ov002_022cd220.player)==0) {
   if(player!=data_ov002_022cd220.player || Ov002_IsZoneUsable(player,slot)==0) return 0;
  }
 } else {
  int i;
  for(i=0;i<count;i++) if((u16)((u8)player|((u8)slot<<8))==data_ov002_022cd220.list[i]) return 0;
 }
 }
 return 0x800;
}
