#include "../game/ov002_duel.h"

struct Self { u16 id, f2; u16 pad4:2, blocked:1, rest4:13; u16 f6; u16 counts[2], masks[2]; };
struct Ctrl { char pad[0x5a8]; int state, turn, flags; };
extern struct Ctrl data_ov002_022ce1a8;

extern char data_ov002_022cf098[];

extern int func_0202e1e0(int x);
extern int func_0202e274(int unused0);
extern int func_0202e2a4(int unused0);
extern int func_ov002_021bc538(int arg0);
extern int func_ov002_021bc5e4(int arg0);
extern int func_ov002_021c9d10(int arg);
extern int func_ov002_021ca1d8(int a);
extern void func_ov002_021d8750(unsigned player, unsigned mask);
extern int func_ov002_021de8d0(int a, int b);
extern int func_ov002_021e26d0(int self_thing, int arg1);
/* The original omits this function's unused parameter. */
extern void func_ov002_021e2a4c();
/* The original omits this function's unused parameter. */
extern void func_ov002_021e2b6c();
extern int func_ov002_022535a4(int ctx, int card_id, int arg2);
extern void func_ov002_0226aec4(int arg0, int arg1);
extern void func_ov002_0226afa4(int arg0, int arg1);
extern void func_ov002_0226afc0(int arg0, int arg1, int arg2);
extern void func_ov002_0227ab74(int a, Ov002CardWord *b, int c, int d, u32 e);
int func_ov002_022189b0(struct Self *self) {
 int player = data_ov002_022cf08c.turnPlayer ^ data_ov002_022ce1a8.turn;
 int i, j, mask, id, offset;
 Ov002Slot *slot;
 Ov002Player *row;
 switch(data_ov002_022ce1a8.state) {
 case 0x80:
  if(self->blocked) return 0;
  self->counts[1]=0; self->counts[0]=0; self->masks[1]=0; self->masks[0]=0;
  mask=func_ov002_021de8d0((int)self,0x1f001f);
  for(i=0,offset=0;i<2;i++,offset+=16) {
   slot=data_ov002_022cf08c.players[i&1].slots;
   for(j=0;j<5;j++,slot++) {
    if(mask & (1<<(j+offset))) {
     id=slot->card.id;
     if(func_0202e1e0(id)!=0 && func_0202e2a4(id)==0 && func_0202e274(id)==0) self->counts[slot->card.player]++;
    }
   }
  }
  return 0x7f;
 case 0x7f:
  data_ov002_022ce1a8.turn=0;
  data_ov002_022ce1a8.flags=func_ov002_021ca1d8(0)|func_ov002_021c9d10(0);
  data_ov002_022ce1a8.flags|=(func_ov002_021ca1d8(1)|func_ov002_021c9d10(1))<<1;
  func_ov002_021e2a4c(); return 0x7e;
 case 0x7e:
  if(self->counts[player]!=0 && func_ov002_021bc538(player)!=0 && ((data_ov002_022ce1a8.flags>>player)&1)) {
   j=0; if(j<*(u32 *)(data_ov002_022cf098+(player&1)*0x868)) { row=&data_ov002_022cf08c.players[player&1]; do {
    if(func_ov002_022535a4(player,self->id,j)) return 0x7d;
   } while(++j<row->handCount); }
   func_ov002_021e26d0(player,1); return 0x79;
  }
  return 0x78;
 case 0x7d:
  func_ov002_0226afa4(player,self->id); return 0x7c;
 case 0x7c:
  j=0; if(j<*(u32 *)(data_ov002_022cf098+(player&1)*0x868)) { row=&data_ov002_022cf08c.players[player&1]; do {
   if(func_ov002_022535a4(player,self->id,j)) {
    func_ov002_0226aec4(player,self->id); return 0x7b;
   }
  } while(++j<row->handCount); }
  func_ov002_021e26d0(player,1); return 0x79;
 case 0x7b:
  func_ov002_0227ab74(player, &data_ov002_022cf08c.players[player&1].hand[data_ov002_022cf08c.replyValues[0]],0,1,0);
  self->counts[player+2] |= 1<<func_ov002_021bc5e4(player);
  self->counts[player]--;
  return self->counts[player]!=0 ? 0x7c:0x78;
 case 0x79:
  func_ov002_0226afc0(1-player,self->id,1); return 0x78;
 case 0x78:
  func_ov002_021e26d0(player,0);
  data_ov002_022ce1a8.turn++;
  return data_ov002_022ce1a8.turn<2 ? 0x7e:0x77;
 case 0x77:
  for(i=0;i<2;i++) { player=data_ov002_022cf08c.turnPlayer^i; func_ov002_021d8750(player,self->masks[player]); }
  func_ov002_021e2b6c(); return 0;
 default: return 0;
 }
}
