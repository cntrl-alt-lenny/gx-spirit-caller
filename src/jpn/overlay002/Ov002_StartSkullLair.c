#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

typedef struct { u16 id; u16 side:1; u16 pad:11; u16 mode:2; u16 pad2:2; u16 f4,f6,count,limit; } Self;
struct Ov002Self { u16 f0; u16 b0:1; };
typedef Self Self02203b8c;
struct State { char pad[0x5b4]; int step; int f5b8; u32 index; };
extern struct State data_ov002_022ce1a8;

extern int data_ov002_022cd664[];

extern void Ov002_ShowPrompt(int player,int text);
extern int Ov002_AskYesNo(int text);
extern void Ov002_OpenCardList(int player,int mode,int card,int filter);
extern int *Ov002_GetChosenListCard(void);
extern void Ov002_SelectListCardByOrder(s32 order);
extern int Ov002_SlotHasEffect(int player,int slot,int effectId);
extern int Ov002_CountMonsters(int arg0);
extern int Ov002_CountMonstersInGrave(int player);
extern int Ov002_GetSlotLevel(int player, int slot);
extern void Ov002_QueueRemoveFromPlayByGraveCopy(int player,void *card,int opposing);
extern int Ov002_RemoveSlotFromPlay(int a,int b,int c,int unused3);
extern int Ov002_IsOwnOccupiedMonsterSlot(struct Ov002Self *self,int player,int idx);
extern int Ov002_CanActivateRemoveMonstersByLevel(Self02203b8c *self, int arg1);
extern int Ov002_CountFittingSlots(void *effect);
extern int Ov002_CountFittingSlotsOf(int effect,int player);
extern void Ov002_StartSlotSelection(int player,int selectionCard,int filter);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_AiChooseListCards(int player,int effectId,int filter,int limit);
int Ov002_StartSkullLair(Self *self, int arg1) {
    int limit, n;
    int low,high;
    int p,s,found;
    u32 id;
    switch (data_ov002_022ce1a8.step) {
    case 0:
        if (self->mode==3) {
            data_ov002_022cf08c.dialogResult=1;
        } else if (Ov002_CanActivateRemoveMonstersByLevel(self, arg1)==2) {
            if (data_ov002_022cd664[self->side]==1) data_ov002_022cf08c.dialogResult=1;
            else Ov002_AskYesNo(0x10e);
        } else data_ov002_022cf08c.dialogResult=0;
        data_ov002_022ce1a8.step++;
        return 0;
    case 1:
        self->count=data_ov002_022cf08c.dialogResult;
        if (data_ov002_022cf08c.dialogResult==0) return 1;
        data_ov002_022ce1a8.step++;
        return 0;
    }
    if (Ov002_SlotHasEffect(self->side,PLAYER_EFFECTS,0x14a0)==0) {
        switch(data_ov002_022ce1a8.step) {
        case 2:
            if(data_ov002_022cd664[self->side]==1) {
                if(Ov002_CountMonstersInGrave(self->side)>12) n=12;
                else n=Ov002_CountMonstersInGrave(self->side);
                for(limit=n;limit>0;limit--) {
                    self->limit=limit;
                    if(Ov002_CountFittingSlotsOf((int)self,1-self->side)!=0) break;
                }
                if(limit==0) {
                    for(limit=1;limit<=n;limit++) {
                        self->limit=limit;
                        if(Ov002_CountFittingSlotsOf((int)self,self->side)!=0) break;
                    }
                }
                Ov002_AiChooseListCards(self->side,self->id,0,limit);
                data_ov002_022ce1a8.step=5;
                data_ov002_022ce1a8.index=0;
                return 0;
            }
            Ov002_ShowPrompt(self->side,0xa4);
            data_ov002_022ce1a8.step++;
            return 0;
        case 3:
            Ov002_OpenCardList(self->side,0x33,self->id,0);
            data_ov002_022ce1a8.step++;
            return 0;
        case 4:
            self->limit=data_ov002_022cf08c.dialogResult;
            if(Ov002_CountFittingSlots(self)==0) {
                data_ov002_022ce1a8.step--;
                return 0;
            }
            data_ov002_022ce1a8.step++;
            data_ov002_022ce1a8.index=0;
            return 0;
        case 5:
            if(data_ov002_022ce1a8.index<data_ov002_022cf08c.dialogResult) {
                Ov002_SelectListCardByOrder(data_ov002_022ce1a8.index+1);
                Ov002_QueueRemoveFromPlayByGraveCopy(self->side,Ov002_GetChosenListCard(),0);
                data_ov002_022ce1a8.index++;
                return 0;
            }
            break;
        }
    } else {
        switch(data_ov002_022ce1a8.step) {
        case 2:
            Ov002_ShowPrompt(self->side,0xa4);
            data_ov002_022ce1a8.step++;
            data_ov002_022ce1a8.index=0;
            return 0;
        case 3:
            if(Ov002_CountMonsters(self->side)==0) {
                data_ov002_022ce1a8.step=5;
                return 0;
            }
            low=data_ov002_022ce1a8.index;
            high=low+Ov002_CountMonsters(self->side);
            found=0;
            for(p=0;p<2;p++) {
                Ov002Slot *slot = data_ov002_022cf08c.players[p & 1].slots;
                for(s=0;s<5;s++,slot++) {
                    id=slot->card.id;
                    int value=Ov002_GetSlotLevel(p,s);
                    if(id!=0 && value>low && value<=high) {
                        found=1;
                        break;
                    }
                }
            }
            if(found==0) {
                data_ov002_022ce1a8.step=5;
                return 0;
            }
            Ov002_StartSlotSelection(self->side,self->id,(int)Ov002_IsOwnOccupiedMonsterSlot);
            data_ov002_022ce1a8.step++;
            return 0;
        case 4:
            if(Ov002_IsTargetPicked()!=0) {
                Ov002_RemoveSlotFromPlay((int)self,data_ov002_022cf08c.selectedPlayer,data_ov002_022cf08c.selectedArea+data_ov002_022cf08c.selectedIndex,0);
                data_ov002_022ce1a8.index++;
                data_ov002_022ce1a8.step--;
            } else {
                if(data_ov002_022ce1a8.index==0) data_ov002_022ce1a8.step=0;
                else {
                    self->limit=data_ov002_022ce1a8.index;
                    if(Ov002_CountFittingSlots(self)!=0) data_ov002_022ce1a8.step++;
                }
            }
            return 0;
        case 5:
            self->limit=data_ov002_022ce1a8.index;
            data_ov002_022ce1a8.step++;
            return 0;
        }
    }
    return 1;
}
