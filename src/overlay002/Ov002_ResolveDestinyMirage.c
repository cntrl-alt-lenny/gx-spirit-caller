#include "game/ov002_choice_ids.h"

typedef unsigned int u32;
typedef unsigned short u16;
struct Obj { u16 id; u16 side : 1; u16 rest : 15; };
struct State { char pad[0x5a8]; int state; int count; int index; };
extern struct State data_ov002_022ce288;
extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_OpenCardList(int player, int mode, int card, int filter);
extern u32 *Ov002_GetListCardByOrder(int order);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_CanSpecialSummon(int a);
extern void func_ov002_021e2b3c(void);
extern void func_ov002_021e2c5c(void);
extern int Ov002_ListCards(int player, int card, int filter);
extern void func_ov002_0227adb8(int player, void *card, int faceUp, int sourceAndFlags);
int Ov002_ResolveDestinyMirage(struct Obj *p) {
    int n;
    switch (data_ov002_022ce288.state) {
    case 0x80:
        if (Ov002_CanSpecialSummon(p->side) == 0) return 0;
        n = Ov002_ListCards(p->side, p->id, 0);
        if (n == 0) return 0;
        if (n >= Ov002_CountFreeMonsterZones(p->side))
            n = Ov002_CountFreeMonsterZones(p->side);
        Ov002_ShowPrompt(p->side, MSG_SUMMON_MONSTERS);
        data_ov002_022ce288.count = n;
        data_ov002_022ce288.index = 0;
        return 0x7f;
    case 0x7f:
        n = data_ov002_022ce288.count;
        if (n >= 0x20) n = 0x20;
        Ov002_OpenCardList(p->side, n + 6, p->id, 0);
        func_ov002_021e2b3c();
        return 0x7e;
    case 0x7e:
        if (data_ov002_022ce288.index < data_ov002_022ce288.count) {
            u32 *entry = Ov002_GetListCardByOrder(data_ov002_022ce288.index + 1);
            func_ov002_0227adb8(p->side, entry, 1, p->id << 16);
            data_ov002_022ce288.index++;
            return 0x7e;
        }
        func_ov002_021e2c5c();
        return 0;
    }
    return 0;
}

