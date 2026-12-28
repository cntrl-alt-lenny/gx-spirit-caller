#include "../game/ov002_effect_steps.h"

extern int gOv002_PlayerTypes[];
extern int Ov002_FitsSlotDestroyOtherFaceUpSpellTrap(Ov002Effect *effect, int player, int slot);
extern int Ov002_CountSlotsWhere(Ov002Effect *effect, Ov002SlotTest test);
extern int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect, Ov002Effect *unusedContext);
extern int Ov002_IsSummonTypeAndAttributeAllowed(int player, int cardId);
extern int Ov002_GetEffectOptionMessage(int id, int index);
extern int Ov002_AskFromFourOptions(int text, int first, int second, int third, int fourth,
        u32 flags);
extern void Ov002_RequestShowSelection(int player, int effectId, int selection);
int Ov002_StartMarkSelfDestroyOrSummon(Ov002Effect *self, Ov002Effect *arg1) {
    int flags;
    int a,b,c;
    Ov002Player *table;
    switch(EFFECTS.startState) {
    case 0:
        flags=0;
        table=&gOv002_Duel.players[self->player & 1];
        if(table->slots[self->slot].card.index*2+table->slots[self->slot].card.player==self->copy) flags|=1;
        if (Ov002_CountSlotsWhere(self, Ov002_FitsSlotDestroyOtherFaceUpSpellTrap)) {
            flags |= 2;
        }
        table=&gOv002_Duel.players[self->player & 1];
        if(table->slots[self->slot].card.index*2+table->slots[self->slot].card.player==self->copy && Ov002_CanActivateSpecialSummonWithFreeZone(self,arg1)) {
            if(Ov002_IsSummonTypeAndAttributeAllowed(self->player,0x19ed)) flags|=4;
        }
        if(gOv002_PlayerTypes[self->player]==1) {
            if(flags & 4) gOv002_Duel.dialogResult=2;
            else if(flags & 2) gOv002_Duel.dialogResult=1;
            else gOv002_Duel.dialogResult=0;
        } else {
            a=Ov002_GetEffectOptionMessage(self->id,0);
            b=Ov002_GetEffectOptionMessage(self->id,1);
            c=Ov002_GetEffectOptionMessage(self->id,2);
            Ov002_AskFromFourOptions(MSG_CHOOSE_EFFECT,a,b,c,0,flags);
        }
        EFFECTS.startState++;
        return 0;
    case 1:
        self->targets[2]=gOv002_Duel.dialogResult+1;
        Ov002_RequestShowSelection(1-self->player,self->id,gOv002_Duel.dialogResult);
        EFFECTS.startState++;
        return 0;
    case 2: return 1;
    }
    return 0;
}
