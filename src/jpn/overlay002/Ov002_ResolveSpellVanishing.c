#include "../game/ov002_duel.h"

struct Node { u16 kind; u16 owner:1; u16 rest:15; };
struct Self022101c4Arg;
struct State { char pad[0x5a8]; int mode; };
extern struct State data_ov002_022ce1a8;

extern void Ov002_SendHandCardToGrave(int player, void *card, int flags);
extern void func_ov002_021e15b4(int player,int id,int all,int flag);
extern void Ov002_QueueSetHandOpen(int player, int open);
extern void Ov002_QueueDeckShuffle(int player);
extern int Ov002_ResolveNegateAndDestroyEffect(int effect, struct Self022101c4Arg *previous);
extern void func_ov002_0226af64(int player);
int Ov002_ResolveSpellVanishing(struct Node *self, u16 *arg) {
 switch(data_ov002_022ce1a8.mode) {
 case 0x80: Ov002_ResolveNegateAndDestroyEffect((int)self,(struct Self022101c4Arg *)arg); return 0x7f;
 case 0x7f: Ov002_QueueSetHandOpen(1-self->owner,1); return 0x7e;
 case 0x7e: {
 int player=1-self->owner;
 unsigned i;
 unsigned id;
 unsigned count=data_ov002_022cf08c.players[player & 1].handCount;
 i=0;
 if (i<count) {
 id=*arg;
 do {
 if (data_ov002_022cf08c.players[player & 1].hand[i].id==id) {
 Ov002_SendHandCardToGrave(player,&data_ov002_022cf08c.players[player & 1].hand[i],1);
 return 0x7e;
 }
 i++;
 } while(i<count);
 }
 return 0x7d;
 }
 case 0x7d: func_ov002_021e15b4(1-self->owner,*arg,1,1); return 0x7c;
 case 0x7c: func_ov002_0226af64(self->owner); return 0x7b;
 case 0x7b: Ov002_QueueSetHandOpen(1-self->owner,0); return 0x7a;
 case 0x7a: Ov002_QueueDeckShuffle(1-self->owner); return 0;
 }
 return 0;
}
