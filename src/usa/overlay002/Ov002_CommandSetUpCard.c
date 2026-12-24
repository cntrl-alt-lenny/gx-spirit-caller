#include "../game/ov002_duel.h"

typedef struct { unsigned int id:13; unsigned int player:1; unsigned int flag:1; unsigned int other:7; unsigned int index:8; unsigned int top:2; } Slot;
typedef struct { unsigned short player:1; unsigned short kind:5; unsigned short extra:8; unsigned short a:1; unsigned short b:1; } Packed;
typedef struct { unsigned short f0,f2,f4,f6; char pad[0x804]; int state; } State;
extern State data_ov002_022ce870;

extern int Card_IsSpecialSummonOnly(int a);
extern int func_ov002_021b0008(int player,int type);
extern int Ov002_TakeNextCardIndex(int bit0);
extern void Ov002_InitMonsterSlot(int,int,Slot *,int,int);
extern void Ov002_InitSpellOrTrapSlot(int,int,Slot *,int);
extern void Ov002_PutOnTopOfDeck(int player,const int *value);
extern void Ov002_AddToExtraDeck(int arg0,int arg1);
extern void Ov002_AddToGrave(Slot *s);
extern void Ov002_AddToRemoved(Slot *,int);
extern void *Ov002_GetCardWord(int player,int kind,int extra);
extern int Ov002_GetRawCardIdAt(int player,int kind,int extra);
extern int func_ov002_0229acd0(int,...);
void Ov002_CommandSetUpCard(void) {
    int player,kind,extra,id,flags,index;
    Packed packed;

    Slot *p;
    player = (data_ov002_022ce870.f0 & 0x8000) ? 1:0;
    kind = data_ov002_022ce870.f2 & 0xff;
    extra = (data_ov002_022ce870.f2 >> 8) & 0xff;
    flags = data_ov002_022ce870.f6;
    id = data_ov002_022ce870.f4;
    if (kind + extra <= 10) { kind += extra; extra = 0; }
    packed.player = (unsigned short)player;
    packed.kind = (unsigned short)kind;
    packed.extra = (unsigned short)extra;
    packed.a = (unsigned short)(flags % 10);
    packed.b = (unsigned short)(flags / 10);
    if ((kind >= 12 ? func_ov002_021b0008(player,kind) : Ov002_GetRawCardIdAt(player,kind,extra)) != 0) {
        ((Slot *)Ov002_GetCardWord(player,kind,extra))->id = id;
        p = Ov002_GetCardWord(player,kind,extra);
        index = ((Slot *)Ov002_GetCardWord(player,kind,extra))->index * 2 + p->player;
        data_ov002_022cf08c.records[index].id = (unsigned short)id;
    } else {
        Slot slot = {0};
        slot.id = id;
        slot.player = player;
        slot.flag = Card_IsSpecialSummonOnly(id);
        slot.index = Ov002_TakeNextCardIndex(player);
        index = slot.index * 2 + slot.player;
        data_ov002_022cf08c.records[index].id = (unsigned short)id;
        if (kind < 5) {
            Ov002_InitMonsterSlot(player,kind,&slot,packed.b,packed.a);
            data_ov002_022cf08c.players[player & 1].slots[kind].flags &= ~0x200000;
            if (Card_IsSpecialSummonOnly(id)) data_ov002_022cf08c.players[player & 1].slots[kind].flags |= 0x10;
        } else if (kind <= 10) {
            Ov002_InitSpellOrTrapSlot(player,kind,&slot,packed.a);
            data_ov002_022cf08c.players[player & 1].slots[kind].flags &= ~0x100000;
        } else {
            slot.flag = 0;
            switch(kind) {
            case 12: Ov002_AddToExtraDeck(player,(int)&slot); break;
            case 13: Ov002_PutOnTopOfDeck(player,(const int *)&slot); break;
            case 14: Ov002_AddToGrave(&slot); break;
            case 15: Ov002_AddToRemoved(&slot,0); break;
            }
        }
    }
    func_ov002_0229acd0(0x1b,*(unsigned short *)&packed,id,index);
    data_ov002_022ce870.state = 0;
}
