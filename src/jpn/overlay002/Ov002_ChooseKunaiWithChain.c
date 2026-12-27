#include "game/ov002_choice_ids.h"
#include "../game/ov002_duel.h"

typedef struct { u16 id; u16 side:1; u16 pad:5; u16 kind:6; u16 rest:4; char gap[8]; u16 result; } Card;
struct Self;
struct State { char pad[0x5b8]; int state; };
struct Context { int side; char gap[0x18]; int slot; };
extern struct State data_ov002_022ce1a8;
extern struct Context gOv002_Battle;
extern int data_ov002_022cd664[];

extern int Ov002_CountFittingSlots(void *effect);
extern int func_ov002_021c1e10(Card *card, int side, int slot);
extern int Ov002_AskFromFourOptions(int text,int first,int second,int third,int fourth,int flags);
extern void Ov002_ShowPrompt(int player,int text);
extern void Ov002_AddTarget(struct Self *effect,int player,int slot);
extern int func_ov002_02280ce4(Card *effect,int player,int exclude,int allowFallback);
extern int Ov002_EffectFitsSlot(int effect,int player,int slot);
extern void Ov002_StartSlotSelection(int player,int selectionCard,int filter);
extern int Ov002_IsTargetPicked(void);
int Ov002_ChooseKunaiWithChain(Card *self) {
    int available, other, side, slot;
    switch (data_ov002_022ce1a8.state) {
    case 0:
        available = Ov002_CountFittingSlots(self) > 0;
        other = 0;
        if ((u16)(self->kind + 0xffee) <= 1) {
            side = gOv002_Battle.side;
            slot = gOv002_Battle.slot;
            if (data_ov002_022cf08c.players[side & 1].slots[slot].card.id != 0 &&
                data_ov002_022cf08c.players[side & 1].slots[slot].value == 0 &&
                func_ov002_021c1e10(self, side, slot) != 0) {
                if (self->side != side) other = 1;
            }
        }
        if (available && other) {
            if (data_ov002_022cd664[self->side] == 1) data_ov002_022cf08c.dialogResult = 2;
            else Ov002_AskFromFourOptions(MSG_CHOOSE_EFFECT, 0x1a0, 0x1a1, 0x1a2, 0, 0xf);
        } else if (other) data_ov002_022cf08c.dialogResult = 0;
        else if (available) data_ov002_022cf08c.dialogResult = 1;
        data_ov002_022ce1a8.state++;
        return 0;
    case 1:
        self->result = data_ov002_022cf08c.dialogResult + 1;
        if (data_ov002_022cf08c.dialogResult != 1)
            Ov002_AddTarget((struct Self *)self, gOv002_Battle.side, gOv002_Battle.slot);
        if (data_ov002_022cf08c.dialogResult == 0) return 1;
        data_ov002_022ce1a8.state++;
        return 0;
    case 2:
        if (data_ov002_022cd664[self->side] == 1) {
            slot = func_ov002_02280ce4(self,self->side,-1,1);
            Ov002_AddTarget((struct Self *)self,self->side,slot);
            return 1;
        }
        Ov002_ShowPrompt(self->side,0x79);
        Ov002_StartSlotSelection(self->side,self->id,(int)Ov002_EffectFitsSlot);
        data_ov002_022ce1a8.state++;
        return 0;
    case 3:
        if (Ov002_IsTargetPicked() != 0) {
            Ov002_AddTarget((struct Self *)self,data_ov002_022cf08c.selectedPlayer,data_ov002_022cf08c.selectedArea + data_ov002_022cf08c.selectedIndex);
            return 1;
        }
        data_ov002_022ce1a8.state--;
        return 0;
    }
    return 0;
}
