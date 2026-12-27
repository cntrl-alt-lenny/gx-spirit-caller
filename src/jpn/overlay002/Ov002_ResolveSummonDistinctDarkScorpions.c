#include "game/ov002_choice_ids.h"
#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

struct Context { u16 f0; u16 bit0:1; u16 rest:15; u16 f4; u16 f6; u16 flags; };
struct State { char pad[0x5a8]; int state; int f5ac; int index; };
extern struct State data_ov002_022ce1a8;

extern int data_ov002_022cd664[];
extern void Ov002_ShowPrompt(int player, int text);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_CanSpecialSummon(int a);
/* These functions ignore their nominal argument; original passes none. */
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
extern int Ov002_GetUnusedDarkScorpionAction(int player, int kind, int index);
extern void func_ov002_02259204(int filter);
extern int Ov002_IsTargetPicked(void);
extern void func_ov002_0227acc8(int player, void *card, int faceUp, int sourceAndFlags);
extern void Ov002_AiPickTarget(int player, int policy, int (*filter)(int,int,int));
int Ov002_ResolveSummonDistinctDarkScorpions(struct Context *self) {
    u32 i;
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        if (Ov002_CanSpecialSummon(self->bit0) == 0) return 0;
        if (Ov002_CountFreeMonsterZones(self->bit0) != 0) {
            i = 0;
            if (i < data_ov002_022cf08c.players[self->bit0 & 1].handCount) do {
                if (Ov002_GetUnusedDarkScorpionAction(self->bit0, HAND, i) != 0) {
                    Ov002_ShowPrompt(self->bit0, MSG_SUMMON_FROM_HAND);
                    func_ov002_021e2a4c();
                    return 0x7f;
                }
                i++;
            } while (i < data_ov002_022cf08c.players[self->bit0 & 1].handCount);
        }
        Ov002_ShowPrompt(self->bit0, MSG_NO_SUMMON);
        return 0;
    case 0x7f:
        if (Ov002_CountFreeMonsterZones(self->bit0) != 0) {
            i = 0;
            if (i < data_ov002_022cf08c.players[self->bit0 & 1].handCount) do {
                if (Ov002_GetUnusedDarkScorpionAction(self->bit0, HAND, i) != 0) {
                    if (data_ov002_022cd664[self->bit0] == 1)
                        Ov002_AiPickTarget(self->bit0, self->f0, Ov002_GetUnusedDarkScorpionAction);
                    else
                        func_ov002_02259204((int)Ov002_GetUnusedDarkScorpionAction);
                    return 0x7e;
                }
                i++;
            } while (i < data_ov002_022cf08c.players[self->bit0 & 1].handCount);
        }
        return 0x7c;
    case 0x7e:
        if (Ov002_IsTargetPicked() == 0) return 0x7c;
        data_ov002_022ce1a8.index = data_ov002_022cf08c.selectedIndex;
        return 0x7d;
    case 0x7d: {
        Ov002Player *row = &data_ov002_022cf08c.players[self->bit0 & 1];
        switch ((unsigned)(*(int *)&row->hand[data_ov002_022ce1a8.index] << 19) >> 19) {
        case 0x1531: self->flags |= 1; break;
        case 0x161e: self->flags |= 2; break;
        case 0x1656: self->flags |= 4; break;
        case 0x1685: self->flags |= 8; break;
        case 0x1686: self->flags |= 0x10; break;
        }
        func_ov002_0227acc8(self->bit0, &data_ov002_022cf08c.players[self->bit0 & 1].hand[data_ov002_022ce1a8.index], 1, 0);
        return 0x7f;
    }
    case 0x7c:
        func_ov002_021e2b6c();
        return 0;
    }
    return 0;
}
