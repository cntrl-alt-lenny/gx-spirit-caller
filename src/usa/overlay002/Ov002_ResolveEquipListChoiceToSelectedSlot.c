#include "game/ov002_choice_ids.h"
#include "game/ov002_areas.h"
#include "../game/ov002_effect.h"

/* targets[0] keeps the chosen card's id, targets[1] its copy. */
typedef struct { unsigned int id:13; unsigned int flag:1; unsigned int rest:8; unsigned int count:8; unsigned int top:2; } Entry;
extern struct { char pad[0x5a8]; int state; } gOv002_Chain;
extern struct { char pad[0xd70]; int a; int b; int c; } data_ov002_022d008c;
extern char *Card_GetName(int id);
extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_OpenCardList(int player,int mode,int card,int filter);
struct Ov002CardWord;
extern struct Ov002CardWord *Ov002_GetChosenListCard(void);
extern int Ov002_FindFreeSpellZone(int self);
extern void Ov002_QueueEquipLink(int player, int packedSource, int packedTarget);
extern void Ov002_QueueMoveCopyToSlot(int sourcePlayer,int area,int copy,int targetPlayer,int slot,
        int faceUp,int battlePosition);
extern void Ov002_QueueShowTargetCopy(int player,int area,int copy);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect,int player,int slot);
extern int Ov002_CanActivateEffect(Ov002Effect *effect, Ov002Effect *context);
extern void Ov002_StartSlotSelection(int player,int selectionCard,int filter);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_FormatText(char *destination,int format, const char *replacement);
int Ov002_ResolveEquipListChoiceToSelectedSlot(Ov002Effect *self, Ov002Effect *q) {
    char text[256];
    Entry *entry;
    int a, total, slot, result;
    switch(gOv002_Chain.state) {
    case 0x80:
        result = Ov002_CanActivateEffect(self,q);
        if (result == 0) return 0;
        Ov002_BeginEventGroup();
        return 0x7f;
    case 0x7f:
        if (Ov002_CanActivateEffect(self,q) == 0) return 0x64;
        Ov002_ShowPrompt(self->player,0x139);
        return 0x7e;
    case 0x7e:
        Ov002_OpenCardList(self->player,LIST_CHOOSE_ONE,self->id,0);
        return 0x7d;
    case 0x7d:
        self->targets[0] = ((Entry *)Ov002_GetChosenListCard())->id;
        entry = (Entry *)Ov002_GetChosenListCard();
        self->targets[1] = ((Entry *)Ov002_GetChosenListCard())->count * 2 + entry->flag;
        Ov002_QueueShowTargetCopy(self->player,GRAVE,self->targets[1]);
        return 0x7c;
    case 0x7c:
        Ov002_FormatText(text,0x45,Card_GetName(self->targets[0]));
        Ov002_ShowPrompt(self->player,(int)text);
        Ov002_StartSlotSelection(self->player,self->id,(int)Ov002_EffectStillFitsSlot);
        return 0x7b;
    case 0x7b:
        if (Ov002_IsTargetPicked() == 0) return 0x7c;
        total = data_ov002_022d008c.b + data_ov002_022d008c.c;
        a = data_ov002_022d008c.a;
        slot = Ov002_FindFreeSpellZone(self->player);
        Ov002_QueueMoveCopyToSlot(self->player,GRAVE,self->targets[1],self->player,slot,1,0);
        result = (u8)self->player | ((u8)slot << 8);
        Ov002_QueueEquipLink(self->player,(u16)result, (u16)((u8)a | ((u8)total << 8)));
        return 0x7f;
    case 0x64:
        Ov002_EndEventGroup();
        return 0;
    }
    return 0;
}


