#include "game/ov002_choice_ids.h"
#include "game/ov002_areas.h"

typedef unsigned short u16;
typedef unsigned char u8;
typedef struct { u16 id; u16 side:1; u16 rest:15; u16 pad[2]; u16 value; u16 count; } Self;
typedef struct { unsigned int id:13; unsigned int flag:1; unsigned int rest:8; unsigned int count:8; unsigned int top:2; } Entry;
extern struct { char pad[0x5a8]; int state; } data_ov002_022ce288;
extern struct { char pad[0xd70]; int a; int b; int c; } data_ov002_022d016c;
extern char *Card_GetName(int id);
extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_OpenCardList(int player,int mode,int card,int filter);
extern int *Ov002_GetChosenListCard(void);
extern int Ov002_FindFreeSpellZone(int self);
extern void func_ov002_021d5d48(int a, int b, int c);
extern void Ov002_QueueMoveCopyToSlot(int sourcePlayer,int area,int copy,int targetPlayer,int slot,
        int faceUp,int battlePosition);
extern void Ov002_QueueShowTargetCopy(int player,int area,int copy);
extern void func_ov002_021e2b3c(void);
extern void func_ov002_021e2c5c(void);
extern int Ov002_EffectStillFitsSlot(int effect,int player,int slot);
extern int Ov002_CanActivateEffect(void *effect,void *context);
extern void Ov002_StartSlotSelection(int player,int selectionCard,int filter);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_FormatText(char *destination,int format, const char *replacement);
int Ov002_ResolveEquipListChoiceToSelectedSlot(Self *self, void *q) {
    char text[256];
    Entry *entry;
    int a, total, slot, result;
    switch(data_ov002_022ce288.state) {
    case 0x80:
        result = Ov002_CanActivateEffect(self,q);
        if (result == 0) return 0;
        func_ov002_021e2b3c();
        return 0x7f;
    case 0x7f:
        if (Ov002_CanActivateEffect(self,q) == 0) return 0x64;
        Ov002_ShowPrompt(self->side,0x139);
        return 0x7e;
    case 0x7e:
        Ov002_OpenCardList(self->side,LIST_CHOOSE_ONE,self->id,0);
        return 0x7d;
    case 0x7d:
        self->value = ((Entry *)Ov002_GetChosenListCard())->id;
        entry = (Entry *)Ov002_GetChosenListCard();
        self->count = ((Entry *)Ov002_GetChosenListCard())->count * 2 + entry->flag;
        Ov002_QueueShowTargetCopy(self->side,GRAVE,self->count);
        return 0x7c;
    case 0x7c:
        Ov002_FormatText(text,0x45,Card_GetName(self->value));
        Ov002_ShowPrompt(self->side,(int)text);
        Ov002_StartSlotSelection(self->side,self->id,(int)Ov002_EffectStillFitsSlot);
        return 0x7b;
    case 0x7b:
        if (Ov002_IsTargetPicked() == 0) return 0x7c;
        total = data_ov002_022d016c.b + data_ov002_022d016c.c;
        a = data_ov002_022d016c.a;
        slot = Ov002_FindFreeSpellZone(self->side);
        Ov002_QueueMoveCopyToSlot(self->side,GRAVE,self->count,self->side,slot,1,0);
        result = (u8)self->side | ((u8)slot << 8);
        func_ov002_021d5d48(self->side, (u16)result, (u16)((u8)a | ((u8)total << 8)));
        return 0x7f;
    case 0x64:
        func_ov002_021e2c5c();
        return 0;
    }
    return 0;
}


