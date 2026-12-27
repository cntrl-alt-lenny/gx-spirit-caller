#include "game/ov002_choice_ids.h"
#include "../game/ov002_duel.h"

struct Self { u16 f0; u16 b0:1; u16 rest:15; };
typedef struct { char pad0[2]; unsigned short bit0:1; unsigned short pad1:15; } S021ef92c;
struct State { char pad[0x5a8]; int state; int index; };
extern struct State data_ov002_022ce1a8;

extern int data_ov002_022cd664[];
extern void Ov002_ShowPrompt(int player, int text);
extern int Ov002_AskYesNo(int text);
extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_CountSlotsWhere(void *effect, int (*test)());
extern int Ov002_DestroySlot(int arg0,int arg1,int arg2);
extern int Ov002_TributeSlot(int a,int b,int c);
extern int Ov002_FitsSlotDestroyAllMonsters(void *effect,int player,int slot);
extern int Ov002_FitsSlotMagicalDimension(S021ef92c *p,int arg1,int arg2);
extern int Ov002_GetOwnListableHandAction(int a,int b,int c);
extern int Ov002_ListCards(int player,int card,int filter);
extern int Ov002_CountFittingSlots(void *effect);
extern void func_ov002_02259204(int filter);
extern void Ov002_StartKind10SlotSelection(int player,int selectionCard,int filter);
extern int Ov002_IsTargetPicked(void);
extern void func_ov002_0227acc8(int player, void *card, int faceUp, int sourceAndFlags);
extern void Ov002_AiPickTarget(int player,int policy,int (*filter)(int,int,int));
int Ov002_ResolveMagicalDimension(struct Self *self) {
    unsigned int i;
    unsigned int count;
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        if (Ov002_CanSpecialSummon(self->b0) == 0) return 0;
        if (Ov002_CountFittingSlots(self) == 0) return 0;
        count = data_ov002_022cf08c.players[self->b0 & 1].handCount;
        for (i = 0; i < count; i++) {
            if (Ov002_ListCards(self->b0,self->f0,i) != 0) return 0x7f;
            count = data_ov002_022cf08c.players[self->b0 & 1].handCount;
        }
        return 0;
    case 0x7f:
        Ov002_ShowPrompt(self->b0,MSG_CHOOSE_TRIBUTE);
        Ov002_StartKind10SlotSelection(self->b0,1,(int)Ov002_FitsSlotMagicalDimension);
        return 0x7e;
    case 0x7e:
        if (Ov002_IsTargetPicked() == 0) return 0x7f;
        Ov002_TributeSlot((int)self,data_ov002_022cf08c.selectedPlayer,data_ov002_022cf08c.selectedArea + data_ov002_022cf08c.selectedIndex);
        return 0x7d;
    case 0x7d:
        if (data_ov002_022cd664[self->b0] == 1) {
            Ov002_AiPickTarget(self->b0,self->f0,Ov002_GetOwnListableHandAction);
        } else {
            Ov002_ShowPrompt(self->b0,MSG_SUMMON_FROM_HAND);
            func_ov002_02259204((int)Ov002_GetOwnListableHandAction);
        }
        return 0x7c;
    case 0x7c:
        if (Ov002_IsTargetPicked() == 0) return 0x7d;
        data_ov002_022ce1a8.index = data_ov002_022cf08c.selectedIndex;
        return 0x7b;
    case 0x7b:
        func_ov002_0227acc8(self->b0,&data_ov002_022cf08c.players[self->b0 & 1].hand[data_ov002_022ce1a8.index],1,self->f0 << 16);
        return 0x7a;
    case 0x7a:
        if (Ov002_CountSlotsWhere(self,Ov002_FitsSlotDestroyAllMonsters) == 0) return 0;
        if (data_ov002_022cd664[self->b0] == 1) data_ov002_022cf08c.dialogResult = 1;
        else Ov002_AskYesNo(0x68);
        return 0x79;
    case 0x79:
        if (data_ov002_022cf08c.dialogResult == 0) return 0;
        Ov002_StartKind10SlotSelection(self->b0,self->f0,(int)Ov002_FitsSlotDestroyAllMonsters);
        return 0x78;
    case 0x78:
        if (Ov002_IsTargetPicked() == 0) return 0x7a;
        Ov002_DestroySlot((int)self,data_ov002_022cf08c.selectedPlayer,data_ov002_022cf08c.selectedArea + data_ov002_022cf08c.selectedIndex);
        return 0;
    default: return 0;
    }
}
