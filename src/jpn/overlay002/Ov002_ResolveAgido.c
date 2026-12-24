#include "../game/ov002_duel.h"

struct Self { u16 card; u16 side:1; u16 slot:5; u16 rest:10; };
struct State { char pad[0x5a8]; int state; };
extern struct State data_ov002_022ce1a8;

extern int data_ov002_022cd664[];

extern int Ov002_AskYesNo(int x);
extern void Ov002_OpenCardList(int a,int b,int c,int d);
extern int *Ov002_GetChosenListCard(void);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_ListCards(int ctx,int card_id,int arg2);
extern void func_ov002_0226b168(int player, int slot);
extern void func_ov002_0227acc8(int side, void *p, int c, int d);
int Ov002_ResolveAgido(struct Self *self) {
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        if (Ov002_CanSpecialSummon(self->side) == 0) return 0;
        if (Ov002_CountFreeMonsterZones(self->side) == 0) return 0;
        func_ov002_0226b168(self->side,self->slot);
        return 0x7f;
    case 0x7f:
        if (Ov002_ListCards(self->side,self->card,data_ov002_022cf08c.replyValues[0]) == 0) return 0;
        if (data_ov002_022cd664[self->side] == 1) data_ov002_022cf08c.dialogResult = 1;
        else Ov002_AskYesNo(0x2f);
        return 0x7e;
    case 0x7e:
        if (data_ov002_022cf08c.dialogResult == 0) return 0;
        Ov002_OpenCardList(self->side,6,self->card,data_ov002_022cf08c.replyValues[0]);
        return 0x7d;
    case 0x7d:
        func_ov002_0227acc8(self->side,Ov002_GetChosenListCard(),1,0);
        return 0;
    }
    return 0;
}
