struct Ov002CardWord;
#include "game/ov002_choice_ids.h"

typedef unsigned int u32;
typedef unsigned short u16;
struct Obj { u16 id; u16 side : 1; u16 rest : 15; };
struct State { char pad[0x5a8]; int state; int count; int index; };
extern struct State gOv002_Chain;
extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_OpenCardList(int player, int mode, int card, int filter);
struct Ov002CardWord;
extern struct Ov002CardWord *Ov002_GetListCardByOrder(int order);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_CanSpecialSummon(int a);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern int Ov002_ListCards(int player, int card, int filter);
extern void Ov002_StartSpecialSummonAskPosition(int player, struct Ov002CardWord *card, int faceUp, int sourceAndFlags);
int Ov002_ResolveDestinyMirage(struct Obj *p) {
    int n;
    switch (gOv002_Chain.state) {
    case 0x80:
        if (Ov002_CanSpecialSummon(p->side) == 0) return 0;
        n = Ov002_ListCards(p->side, p->id, 0);
        if (n == 0) return 0;
        if (n >= Ov002_CountFreeMonsterZones(p->side))
            n = Ov002_CountFreeMonsterZones(p->side);
        Ov002_ShowPrompt(p->side, MSG_SUMMON_MONSTERS);
        gOv002_Chain.count = n;
        gOv002_Chain.index = 0;
        return 0x7f;
    case 0x7f:
        n = gOv002_Chain.count;
        if (n >= 0x20) n = 0x20;
        Ov002_OpenCardList(p->side, n + 6, p->id, 0);
        Ov002_BeginEventGroup();
        return 0x7e;
    case 0x7e:
        if (gOv002_Chain.index < gOv002_Chain.count) {
            struct Ov002CardWord *entry = Ov002_GetListCardByOrder(gOv002_Chain.index + 1);
            Ov002_StartSpecialSummonAskPosition(p->side, entry, 1, p->id << 16);
            gOv002_Chain.index++;
            return 0x7e;
        }
        Ov002_EndEventGroup();
        return 0;
    }
    return 0;
}

