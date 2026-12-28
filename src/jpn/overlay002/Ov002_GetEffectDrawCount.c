#include "../game/ov002_effect.h"
#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_CountFieldCardsIncludingBattle(int player);
extern int Ov002_CountInGrave(int side, u32 id);
int Ov002_GetEffectDrawCount(Ov002Effect *self) {
 int result=0;
 switch(self->id) {
 case 0x1082: case 0x11c2: case 0x139f: case 0x1403: case 0x145a:
 case 0x1533: case 0x1563: case 0x15dc: case 0x161a: case 0x16bb:
 case 0x16c1: case 0x16cd: case 0x16f7: case 0x16fb: case 0x1740:
 case 0x17d5: case 0x1911: case 0x191a: case 0x1a07: case 0x1a0b:
 case 0x1a1f: case 0x1a22: case 0x1a90: case 0x1ae9: case 0x1b1a:
 result=1; break;
 case 0x1175: case 0x12ec: case 0x1353: case 0x1662: case 0x16d2:
 case 0x1a5b: case 0x1b04: case 0x1b26:
 result=2; break;
 case 0x1748: case 0x1790: result=3; break;
 case 0x1567: result=2-gOv002_Duel.players[self->player & 1].handCount; break;
 case 0x1501: result=5-gOv002_Duel.players[self->player & 1].handCount; break;
 case 0x1776: result=self->targets[2]==1?1:2; break;
 case 0x17d6: result=Ov002_SlotHasEffect(self->player,PLAYER_EFFECTS,self->id)+1; break;
 case 0x1888: result=Ov002_CountInGrave(self->player,self->id)+1; break;
 case 0x18f9:
 if (gOv002_Duel.players[self->player & 1].handCount==0) {
 Ov002CardWord *slot = &gOv002_Duel.players[self->player & 1].slots[self->slot].card;
 int count=Ov002_CountFieldCardsIncludingBattle(self->player);
 if(count==(self->copy==slot->index*2+slot->player)) result=2;
 }
 break;
 case 0x1966:
 if(self->player!=self->valueBit11) {
 if(self->player==self->eventPlayer) result=1;
 }
 result++; break;
 case 0x19c7: case 0x1a63: result=1; break;
 }
 return result;
}
