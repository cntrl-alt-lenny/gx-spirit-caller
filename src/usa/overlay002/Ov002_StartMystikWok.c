#include "../game/ov002_duel.h"
#include "game/ov002_core.h"

struct Obj { u16 id; u16 side:1; u16 rest:15; u16 pad[2]; u16 a,b,result; };
struct State { char pad[0x5b4]; int step; };
extern struct State gOv002_Chain;

extern int gOv002_PlayerTypes[];
extern void Ov002_RequestTributeChoice(int player, unsigned short excludedLocation, int options);
extern void Ov002_ComputeCardStats(int player,int slot,Ov002CardStats *stats);
extern int Ov002_AskFromFourOptions(int text, int first, int second, int third, int fourth,
        u32 flags);
extern void Ov002_TributeOwnSlot(int a,int b);
extern void Ov002_RequestShowSelection(int player,int effectId,int selection);
int Ov002_StartMystikWok(struct Obj *self) {
    Ov002CardStats stats;
    switch(gOv002_Chain.step) {
    case 0:
        Ov002_RequestTributeChoice(self->side,65535,0);
        gOv002_Chain.step++;
        return 0;
    case 1:
        Ov002_ComputeCardStats((unsigned char)gOv002_Duel.replyValues[0],(unsigned char)(gOv002_Duel.replyValues[0] >> 8),&stats);
        self->a = stats.attack > 65535 ? 65535 : stats.attack;
        self->b = stats.defense > 65535 ? 65535 : stats.defense;
        if(gOv002_PlayerTypes[self->side] == 1) {
            gOv002_Duel.dialogResult = self->a < self->b ? 1 : 0;
        } else {
            Ov002_AskFromFourOptions(129,408,409,0,0,15);
        }
        gOv002_Chain.step++;
        return 0;
    case 2:
        Ov002_TributeOwnSlot((unsigned char)gOv002_Duel.replyValues[0],(unsigned char)(gOv002_Duel.replyValues[0] >> 8));
        gOv002_Chain.step++;
        return 0;
    case 3:
        switch(gOv002_Duel.dialogResult) {
        case 0: self->result=self->a; break;
        case 1: self->result=self->b; break;
        }
        Ov002_RequestShowSelection(1-self->side,self->id,gOv002_Duel.dialogResult);
        gOv002_Chain.step++;
        return 0;
    default: return 1;
    }
}
