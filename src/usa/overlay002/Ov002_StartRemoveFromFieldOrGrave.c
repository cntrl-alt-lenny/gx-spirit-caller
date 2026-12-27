#include "game/ov002_choice_ids.h"
#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

struct Flags { u16 bit0:1; u16 rest:15; };
struct Self { u16 id; struct Flags flags; u16 pad[2]; u16 count; };
struct F021f4a4c_F2 { u16 bit0:1; u16 fld5:5; u16 rest:10; };
struct F021f4a4c_Self { u16 pad0; struct F021f4a4c_F2 f2; };
struct Ov002Self { u16 f0; u16 b0:1; };
struct State { char pad[0x5b4]; int step; };
extern struct State data_ov002_022ce1a8;

extern int Ov002_SlotHasEffect(int player,int slot,int effectId);
extern int Ov002_StartMarkOncePerTurn(struct F021f4a4c_Self *effect,int unused1);
extern int Ov002_CanRemoveFromGrave(int arg0,int arg1);
extern int Ov002_CountListableCards(int player,int card,int filter);
extern void Ov002_QueueShowCardEffect(int player,int cardId);
extern void Ov002_ShowPrompt(int player,int text);
extern int Ov002_CountMonsters(int arg0);
extern void Ov002_StartSlotSelection(int player,int selectionCard,int filter);
extern int Ov002_IsOwnOccupiedMonsterSlot(struct Ov002Self *self,int player,int idx);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_RemoveSlotFromPlay(int a,int b,int c,int unused3);
extern void Ov002_OpenCardList(int player,int mode,int card,int filter);
extern u32 *Ov002_GetListCardByOrder(int order);
extern void Ov002_QueueRemoveFromPlayByGraveCopy(int player,void *card,int opposing);
int Ov002_StartRemoveFromFieldOrGrave(struct Self *self,int arg1) {
    int found;
    u32 i;
    found=Ov002_SlotHasEffect(self->flags.bit0,PLAYER_EFFECTS,0x14a0);
    if (data_ov002_022ce1a8.step==0) {
        Ov002_StartMarkOncePerTurn((struct F021f4a4c_Self *)self,arg1);
        self->count=0;
        if (!Ov002_CanRemoveFromGrave(self->flags.bit0,self->flags.bit0)) return -1;
        if (!found) {
            if (!Ov002_CountListableCards(self->flags.bit0,self->id,0)) return -1;
        }
    }
    if (found) {
        switch(data_ov002_022ce1a8.step) {
        case 0:
            Ov002_QueueShowCardEffect(self->flags.bit0,0x14a0);
            Ov002_ShowPrompt(self->flags.bit0,0x50);
            data_ov002_022ce1a8.step++;
            return 0;
        case 1:
            if (!Ov002_CountMonsters(self->flags.bit0)) return 1;
            Ov002_StartSlotSelection(self->flags.bit0,self->id,(int)Ov002_IsOwnOccupiedMonsterSlot);
            data_ov002_022ce1a8.step++;
            return 0;
        case 2:
            if (Ov002_IsTargetPicked()) {
                Ov002_RemoveSlotFromPlay((int)self,data_ov002_022cf08c.selectedPlayer,data_ov002_022cf08c.selectedArea+data_ov002_022cf08c.selectedIndex,0);
                self->count++;
                if (self->count==3) return 1;
                data_ov002_022ce1a8.step--;
            } else {
                if (self->count!=0) return 1;
            }
            return 0;
        }
    } else {
        switch(data_ov002_022ce1a8.step) {
        case 0:
            Ov002_ShowPrompt(self->flags.bit0,MSG_REMOVE_FROM_GRAVE);
            data_ov002_022ce1a8.step++;
            return 0;
        case 1:
            Ov002_OpenCardList(self->flags.bit0,0x2a,self->id,0);
            data_ov002_022ce1a8.step++;
            return 0;
        case 2:
            for(i=0;i<data_ov002_022cf08c.dialogResult;i++) {
                u32 *p=Ov002_GetListCardByOrder(i+1);
                Ov002_QueueRemoveFromPlayByGraveCopy(self->flags.bit0,p,0);
            }
            self->count=data_ov002_022cf08c.dialogResult;
            data_ov002_022ce1a8.step++;
            return 0;
        }
    }
    return 1;
}
