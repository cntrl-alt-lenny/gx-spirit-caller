#include "game/ov002_choice_ids.h"

typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef struct {
    u16 id;
    u16 bit0:1;
    u16 field:5;
    u16 rest:8;
    u16 bit14:1;
    u16 bit15:1;
    u16 pad[2];
    u16 count;
    u16 total;
} Obj;
struct Global { char pad[0x5a8]; int state; int value; };
extern struct Global data_ov002_022ce288;
extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_OpenCardList(int player, int mode, int card, int filter);
extern u32 *Ov002_GetListCardByOrder(int order);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_FindFreeMonsterZone(int arg0);
extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effect, int kind,
        unsigned short value);
extern void func_ov002_021e2b3c(void);
extern void func_ov002_021e2c5c(void);
extern int Ov002_CanActivateSpecialSummonFromList(Obj *effect, int unused1);
extern int Ov002_ListCards(int player,int card,int filter);
extern void func_ov002_0227adb8(int player, void *card, int faceUp, int sourceAndFlags);
int Ov002_ResolveHystericParty(Obj *p, int arg1) {
    u32 side = p->bit0 ^ p->bit14;
    u32 bit = p->bit0;
    switch(data_ov002_022ce288.state) {
    case 0x80: {
        int n;
        if (Ov002_CanActivateSpecialSummonFromList(p, arg1) == 0) return 0;
        n = Ov002_CountFreeMonsterZones(side);
        if (n < Ov002_ListCards(side,p->id,0))
            p->total = Ov002_CountFreeMonsterZones(side);
        else
            p->total = Ov002_ListCards(side,p->id,0);
        if (p->total == 0) return 0;
        Ov002_ShowPrompt(side,MSG_SUMMON_MONSTERS);
        return 0x7e;
    }
    case 0x7e: {
        u32 n = p->total;
        if (n >= 0x20) n = 0x20;
        Ov002_OpenCardList(side,n+6,p->id,0);
        p->count = 0;
        func_ov002_021e2b3c();
        return 0x7d;
    }
    case 0x7d:
        if (p->count < p->total) {
            data_ov002_022ce288.value = Ov002_FindFreeMonsterZone(side);
            func_ov002_0227adb8(side,Ov002_GetListCardByOrder(p->count+1),1,p->id<<16);
            return 0x7c;
        }
        func_ov002_021e2c5c();
        return 0;
    case 0x7c:
        Ov002_QueueAddSlotEffect(side,data_ov002_022ce288.value,(u16)((u8)bit | ((u8)p->field<<8)),6,0);
        p->count++;
        return 0x7d;
    }
    return 0;
}



