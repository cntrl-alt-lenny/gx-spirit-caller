#include "game/ov002_choice_ids.h"
#include "../game/ov002_duel.h"

struct Self { u16 card; u16 side:1; u16 slot:5; u16 rest:10; };
struct State { char pad[0x5a8]; int state; };
extern struct State gOv002_Chain;

extern int gOv002_PlayerTypes[];

extern int Ov002_AskYesNo(int text);
extern void Ov002_OpenCardList(int player,int mode,int card,int filter);
extern Ov002CardWord *Ov002_GetChosenListCard(void);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_ListCards(int player,int card,int filter);
extern void Ov002_RequestDieRoll(int player, int slot);
extern void Ov002_StartSpecialSummonAskPosition(int player, Ov002CardWord *card, int faceUp, int sourceAndFlags);
int Ov002_ResolveAgido(struct Self *self) {
    switch (gOv002_Chain.state) {
    case 0x80:
        if (Ov002_CanSpecialSummon(self->side) == 0) return 0;
        if (Ov002_CountFreeMonsterZones(self->side) == 0) return 0;
        Ov002_RequestDieRoll(self->side,self->slot);
        return 0x7f;
    case 0x7f:
        if (Ov002_ListCards(self->side,self->card,gOv002_Duel.replyValues[0]) == 0) return 0;
        if (gOv002_PlayerTypes[self->side] == 1) gOv002_Duel.dialogResult = 1;
        else Ov002_AskYesNo(0x2f);
        return 0x7e;
    case 0x7e:
        if (gOv002_Duel.dialogResult == 0) return 0;
        Ov002_OpenCardList(self->side,LIST_CHOOSE_ONE,self->card,
                gOv002_Duel.replyValues[0]);
        return 0x7d;
    case 0x7d:
        Ov002_StartSpecialSummonAskPosition(self->side,Ov002_GetChosenListCard(),1,0);
        return 0;
    }
    return 0;
}
