#include "../game/ov002_duel.h"
#include "../game/ov002_selection.h"

struct Node {
 unsigned short id;
 unsigned short side:1; unsigned short index:5; unsigned short :10;
 unsigned short :2; unsigned short blocked:1; unsigned short :3; unsigned short key:9; unsigned short :1;
 unsigned short pad[3]; unsigned short enabled;
};
struct State { char pad[0x5a8]; int state; };

extern struct State gOv002_Chain;
extern int gOv002_PlayerTypes[];
extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_AddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);
extern void Ov002_QueueSetHandOpen(int player, int open);
extern void Ov002_StartLocalSelection(int kind);
extern void Ov002_RequestCardPrompt(int player, int effectId);
extern int Ov002_GetNormalSummonOrSetMask(int player, int copy);
extern int Ov002_StartSelectedSummon(int normalOrSet, int special, int options);
extern void Ov002_AiChooseHandSummonOrSet(int player);
int Ov002_ResolveUltimateOffering(struct Node *self) {
 unsigned side;
 unsigned key;
 if (self->blocked) return 0;
 side = self->side;
 key = self->key;
 if (key != gOv002_Duel.players[side & 1].slots[self->index].card.index * 2 + gOv002_Duel.players[side & 1].slots[self->index].card.player) return 0;
 if (gOv002_Duel.flags & 1) return 0;
 if (self->enabled == 0) return 0;
 switch(gOv002_Chain.state) {
 case 0x80: {
 unsigned i, count=0;
 unsigned limit = gOv002_Duel.players[side & 1].handCount;
 for (i=0; i < limit; i++) {
 if (Ov002_GetNormalSummonOrSetMask(self->side, gOv002_Duel.players[self->side & 1].hand[i].index * 2 + gOv002_Duel.players[self->side & 1].hand[i].player)) count++;
 limit = gOv002_Duel.players[self->side & 1].handCount;
 }
 if(count == 0) return 0x78;
 Ov002_ShowPrompt(self->side,0x27);
 return 0x7f;
 }
 case 0x7f:
 gOv002_Selection.option=0;
 side=self->side;
 if(gOv002_PlayerTypes[side] == 1) Ov002_AiChooseHandSummonOrSet(side);
 else Ov002_StartLocalSelection(6);
 return 0x7e;
 case 0x7e:
 if(gOv002_Duel.selectionDone == 0) return 0x80;
 if(gOv002_Duel.selectedAction != 4 && gOv002_Duel.selectedAction != 6) return 0x7f;
 Ov002_StartSelectedSummon(gOv002_Duel.selectedAction == 4 ? 1 : 0,0,0);
 return 0x7d;
 case 0x7d:
 if(gOv002_Selection.flag3) return 0x7f;
 Ov002_AddPlayerEffect(side,self->id,1,0);
 return 0;
 case 0x78:
 Ov002_QueueSetHandOpen(side,1);
 Ov002_RequestCardPrompt(1-self->side,self->id);
 return 0x77;
 case 0x77:
 Ov002_QueueSetHandOpen(side,0);
 return 0;
 }
 return 0;
}
