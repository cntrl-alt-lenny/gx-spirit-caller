#include "game/ov002_choice_ids.h"
#include "game/ov002_duel.h"

struct Self { u16 card; u16 side:1; u16 slot:5; u16 rest:10; };
struct State { char pad[0x5a8]; int state; };
extern struct State data_ov002_022ce288;

extern int data_ov002_022cd744[];

extern int Ov002_AskYesNo(int text);
extern void Ov002_OpenCardList(int player,int mode,int card,int filter);
extern int *Ov002_GetChosenListCard(void);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_ListCards(int player,int card,int filter);
extern void Ov002_RequestDieRoll(int player, int slot);
extern void func_ov002_0227adb8(int player, void *card, int faceUp, int sourceAndFlags);
int Ov002_ResolveAgido(struct Self *self) {
    switch (data_ov002_022ce288.state) {
    case 0x80:
        if (Ov002_CanSpecialSummon(self->side) == 0) return 0;
        if (Ov002_CountFreeMonsterZones(self->side) == 0) return 0;
        Ov002_RequestDieRoll(self->side,self->slot);
        return 0x7f;
    case 0x7f:
        if (Ov002_ListCards(self->side,self->card,data_ov002_022cf16c.replyValues[0]) == 0) return 0;
        if (data_ov002_022cd744[self->side] == 1) data_ov002_022cf16c.dialogResult = 1;
        else Ov002_AskYesNo(0x2f);
        return 0x7e;
    case 0x7e:
        if (data_ov002_022cf16c.dialogResult == 0) return 0;
        Ov002_OpenCardList(self->side,LIST_CHOOSE_ONE,self->card,
                data_ov002_022cf16c.replyValues[0]);
        return 0x7d;
    case 0x7d:
        func_ov002_0227adb8(self->side,Ov002_GetChosenListCard(),1,0);
        return 0;
    }
    return 0;
}
