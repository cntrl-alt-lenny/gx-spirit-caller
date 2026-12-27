#include "../game/ov002_duel.h"

struct Self { u16 id, f2; u16 pad4:2, blocked:1, rest4:13; u16 f6; u16 counts[2], masks[2]; };
struct Ctrl { char pad[0x5a8]; int state, turn, flags; };
extern struct Ctrl data_ov002_022ce1a8;

extern char data_ov002_022cf098[];

extern int Card_IsMonster(int id);
extern int Card_IsFusion(int id);
extern int Card_IsToken(int id);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_FindFreeMonsterZone(int arg0);
extern int Ov002_LacksPlayerEffect1A1B(int arg);
extern int Ov002_CanSpecialSummon(int a);
extern void func_ov002_021d8750(unsigned player, unsigned mask);
extern int Ov002_ReturnSlotsToHand(int a, int b);
extern void Ov002_QueueSetHandOpen(int player, int open);
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
extern int Ov002_ListCards(int player, int card, int filter);
extern void Ov002_RequestChooseHandCard(int player, int effectId);
extern void Ov002_RequestCardPrompt(int player, int effectId);
extern void Ov002_RequestCardPromptWithValue(int player, int effectId, int value);
extern void func_ov002_0227ab74(int player, Ov002CardWord *card, int faceUp, int position,
        u32 sourceAndFlags);
int Ov002_ResolveMajorRiot(struct Self *self) {
 int player = data_ov002_022cf08c.turnPlayer ^ data_ov002_022ce1a8.turn;
 int i, j, mask, id, offset;
 Ov002Slot *slot;
 Ov002Player *row;
 switch(data_ov002_022ce1a8.state) {
 case 0x80:
  if(self->blocked) return 0;
  self->counts[1]=0; self->counts[0]=0; self->masks[1]=0; self->masks[0]=0;
  mask=Ov002_ReturnSlotsToHand((int)self,0x1f001f);
  for(i=0,offset=0;i<2;i++,offset+=16) {
   slot=data_ov002_022cf08c.players[i&1].slots;
   for(j=0;j<5;j++,slot++) {
    if(mask & (1<<(j+offset))) {
     id=slot->card.id;
     if(Card_IsMonster(id)!=0 && Card_IsToken(id)==0 && Card_IsFusion(id)==0) self->counts[slot->card.player]++;
    }
   }
  }
  return 0x7f;
 case 0x7f:
  data_ov002_022ce1a8.turn=0;
  data_ov002_022ce1a8.flags=Ov002_CanSpecialSummon(0)|Ov002_LacksPlayerEffect1A1B(0);
  data_ov002_022ce1a8.flags|=(Ov002_CanSpecialSummon(1)|Ov002_LacksPlayerEffect1A1B(1))<<1;
  func_ov002_021e2a4c(); return 0x7e;
 case 0x7e:
  if(self->counts[player]!=0 && Ov002_CountFreeMonsterZones(player)!=0 && ((data_ov002_022ce1a8.flags>>player)&1)) {
   j=0; if(j<*(u32 *)(data_ov002_022cf098+(player&1)*0x868)) { row=&data_ov002_022cf08c.players[player&1]; do {
    if(Ov002_ListCards(player,self->id,j)) return 0x7d;
   } while(++j<row->handCount); }
   Ov002_QueueSetHandOpen(player,1); return 0x79;
  }
  return 0x78;
 case 0x7d:
  Ov002_RequestCardPrompt(player,self->id); return 0x7c;
 case 0x7c:
  j=0; if(j<*(u32 *)(data_ov002_022cf098+(player&1)*0x868)) { row=&data_ov002_022cf08c.players[player&1]; do {
   if(Ov002_ListCards(player,self->id,j)) {
    Ov002_RequestChooseHandCard(player,self->id); return 0x7b;
   }
  } while(++j<row->handCount); }
  Ov002_QueueSetHandOpen(player,1); return 0x79;
 case 0x7b:
  func_ov002_0227ab74(player, &data_ov002_022cf08c.players[player&1].hand[data_ov002_022cf08c.replyValues[0]],0,1,0);
  self->counts[player+2] |= 1<<Ov002_FindFreeMonsterZone(player);
  self->counts[player]--;
  return self->counts[player]!=0 ? 0x7c:0x78;
 case 0x79:
  Ov002_RequestCardPromptWithValue(1-player,self->id,1); return 0x78;
 case 0x78:
  Ov002_QueueSetHandOpen(player,0);
  data_ov002_022ce1a8.turn++;
  return data_ov002_022ce1a8.turn<2 ? 0x7e:0x77;
 case 0x77:
  for(i=0;i<2;i++) { player=data_ov002_022cf08c.turnPlayer^i; func_ov002_021d8750(player,self->masks[player]); }
  func_ov002_021e2b6c(); return 0;
 default: return 0;
 }
}
