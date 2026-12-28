#include "game/ov002_choice_ids.h"
#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

struct Context { u16 f0; u16 bit0:1; u16 rest:15; u16 f4; u16 f6; u16 flags; };
struct State { char pad[0x5a8]; int state; int f5ac; int index; };
extern struct State gOv002_Chain;

extern int gOv002_PlayerTypes[];
extern void Ov002_ShowPrompt(int player, int text);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_CanSpecialSummon(int a);
/* These functions ignore their nominal argument; original passes none. */
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern int Ov002_GetUnusedDarkScorpionAction(int player, int area, int index);
extern void Ov002_StartKind7LocalSelection(Ov002AiFilter filter);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_StartSpecialSummonAskPosition(int player, Ov002CardWord *card, int faceUp, int sourceAndFlags);
extern void Ov002_AiPickTarget(int player, int policy, Ov002AiFilter filter);
int Ov002_ResolveSummonDistinctDarkScorpions(struct Context *self) {
    u32 i;
    switch (gOv002_Chain.state) {
    case 0x80:
        if (Ov002_CanSpecialSummon(self->bit0) == 0) return 0;
        if (Ov002_CountFreeMonsterZones(self->bit0) != 0) {
            i = 0;
            if (i < gOv002_Duel.players[self->bit0 & 1].handCount) do {
                if (Ov002_GetUnusedDarkScorpionAction(self->bit0, HAND, i) != 0) {
                    Ov002_ShowPrompt(self->bit0, MSG_SUMMON_FROM_HAND);
                    Ov002_BeginEventGroup();
                    return 0x7f;
                }
                i++;
            } while (i < gOv002_Duel.players[self->bit0 & 1].handCount);
        }
        Ov002_ShowPrompt(self->bit0, MSG_NO_SUMMON);
        return 0;
    case 0x7f:
        if (Ov002_CountFreeMonsterZones(self->bit0) != 0) {
            i = 0;
            if (i < gOv002_Duel.players[self->bit0 & 1].handCount) do {
                if (Ov002_GetUnusedDarkScorpionAction(self->bit0, HAND, i) != 0) {
                    if (gOv002_PlayerTypes[self->bit0] == 1)
                        Ov002_AiPickTarget(self->bit0, self->f0, Ov002_GetUnusedDarkScorpionAction);
                    else
                        Ov002_StartKind7LocalSelection(Ov002_GetUnusedDarkScorpionAction);
                    return 0x7e;
                }
                i++;
            } while (i < gOv002_Duel.players[self->bit0 & 1].handCount);
        }
        return 0x7c;
    case 0x7e:
        if (Ov002_IsTargetPicked() == 0) return 0x7c;
        gOv002_Chain.index = gOv002_Duel.selectedIndex;
        return 0x7d;
    case 0x7d: {
        Ov002Player *row = &gOv002_Duel.players[self->bit0 & 1];
        switch ((unsigned)(*(int *)&row->hand[gOv002_Chain.index] << 19) >> 19) {
        case 0x1531: self->flags |= 1; break;
        case 0x161e: self->flags |= 2; break;
        case 0x1656: self->flags |= 4; break;
        case 0x1685: self->flags |= 8; break;
        case 0x1686: self->flags |= 0x10; break;
        }
        Ov002_StartSpecialSummonAskPosition(self->bit0, &gOv002_Duel.players[self->bit0 & 1].hand[gOv002_Chain.index], 1, 0);
        return 0x7f;
    }
    case 0x7c:
        Ov002_EndEventGroup();
        return 0;
    }
    return 0;
}
