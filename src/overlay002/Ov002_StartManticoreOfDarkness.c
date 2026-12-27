#include "game/ov002_choice_ids.h"

typedef unsigned short u16;
typedef unsigned int u32;
struct Obj { u16 id; u16 side:1; u16 field:5; u16 rest:10; u16 low:6; u16 index:9; u16 top:1; };
struct State { char pad[0x5b4]; int step; };
struct Pending { char pad[0xd44]; int choice; char gap[0x28]; int side; int kind; int index; };
struct Player { char pad[0x120]; u32 cards[0x1d2]; };
extern struct State data_ov002_022ce288;
extern struct Pending data_ov002_022d016c;
extern int data_ov002_022cd744[];
extern struct Player data_ov002_022cf16c[];
extern void Ov002_ShowPrompt(int player,int text);
extern int Ov002_AskYesNoAboutCard(int question,int copy);
extern int Ov002_CountFaceUpCardsOf(int player, int id);
extern void Ov002_QueueCardActivation(int player,int area,int copy);
extern int func_ov002_021f8a14(u32 a,int b,int c);
extern void Ov002_AiPickTarget(int player,int policy,int (*filter)(u32,int,int));
extern void func_ov002_022592ec(int filter);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_SendHandCardToGrave(int player, void *card, int flags);
extern int Ov002_SendSlotWithoutSourceId(void *arg0,int arg1,int arg2);
int Ov002_StartManticoreOfDarkness(struct Obj *self) {
    switch(data_ov002_022ce288.step) {
    case 0:
        if(data_ov002_022cd744[self->side] == 1) {
            if(Ov002_CountFaceUpCardsOf(self->side,self->id) != 0)
                data_ov002_022d016c.choice=0;
            else
                data_ov002_022d016c.choice=1;
        } else {
            Ov002_AskYesNoAboutCard(250,self->index);
        }
        data_ov002_022ce288.step++;
        return 0;
    case 1:
        if(data_ov002_022d016c.choice == 0) return -1;
        Ov002_QueueCardActivation(self->side,self->field,self->index);
        data_ov002_022ce288.step++;
        return 0;
    case 2:
        Ov002_ShowPrompt(self->side,MSG_SEND_TO_GRAVE);
        if(data_ov002_022cd744[self->side] == 1)
            Ov002_AiPickTarget(self->side,self->id,func_ov002_021f8a14);
        else
            func_ov002_022592ec((int)func_ov002_021f8a14);
        data_ov002_022ce288.step++;
        return 0;
    case 3:
        if(Ov002_IsTargetPicked() != 0) {
            if(data_ov002_022d016c.kind == 11) {
                Ov002_SendHandCardToGrave(data_ov002_022d016c.side,&data_ov002_022cf16c[data_ov002_022d016c.side & 1].cards[data_ov002_022d016c.index],0);
            } else {
                Ov002_SendSlotWithoutSourceId(self,data_ov002_022d016c.side,data_ov002_022d016c.kind+data_ov002_022d016c.index);
            }
            return 1;
        }
        data_ov002_022ce288.step--;
        return 0;
    default: return 1;
    }
}

