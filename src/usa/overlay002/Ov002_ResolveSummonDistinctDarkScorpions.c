#include "../game/ov002_chain.h"
#include "game/ov002_choice_ids.h"

extern int gOv002_PlayerTypes[];
extern void Ov002_ShowPrompt(int player, int text);
extern int Ov002_CountFreeMonsterZones(int player);
extern int Ov002_CanSpecialSummon(int player);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern int Ov002_GetUnusedDarkScorpionAction(int player, int area, int index);
extern void Ov002_StartKind7LocalSelection(Ov002AiFilter filter);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_StartSpecialSummonAskPosition(int player, Ov002CardWord *card, int faceUp,
        int sourceAndFlags);
extern void Ov002_AiPickTarget(int player, int policy, Ov002AiFilter filter);

int Ov002_ResolveSummonDistinctDarkScorpions(Ov002Effect *self) {
    u32 i;
    switch (EFFECTS.resolveResult) {
    case 0x80:
        if (Ov002_CanSpecialSummon(self->player) == 0) {
            return 0;
        }
        if (Ov002_CountFreeMonsterZones(self->player) != 0) {
            i = 0;
            if (i < gOv002_Duel.players[self->player & 1].handCount) {
                do {
                    if (Ov002_GetUnusedDarkScorpionAction(self->player, HAND, i) != 0) {
                        Ov002_ShowPrompt(self->player, MSG_SUMMON_FROM_HAND);
                        Ov002_BeginEventGroup();
                        return 0x7f;
                    }
                    i++;
                } while (i < gOv002_Duel.players[self->player & 1].handCount);
            }
        }
        Ov002_ShowPrompt(self->player, MSG_NO_SUMMON);
        return 0;
    case 0x7f:
        if (Ov002_CountFreeMonsterZones(self->player) != 0) {
            i = 0;
            if (i < gOv002_Duel.players[self->player & 1].handCount) {
                do {
                    if (Ov002_GetUnusedDarkScorpionAction(self->player, HAND, i) != 0) {
                        if (gOv002_PlayerTypes[self->player] == 1) {
                            Ov002_AiPickTarget(self->player, self->id,
                                    Ov002_GetUnusedDarkScorpionAction);
                        } else {
                            Ov002_StartKind7LocalSelection(Ov002_GetUnusedDarkScorpionAction);
                        }
                        return 0x7e;
                    }
                    i++;
                } while (i < gOv002_Duel.players[self->player & 1].handCount);
            }
        }
        return 0x7c;
    case 0x7e:
        if (Ov002_IsTargetPicked() == 0) {
            return 0x7c;
        }
        EFFECTS.dieAttempt = gOv002_Duel.selectedIndex;
        return 0x7d;
    case 0x7d: {
        Ov002Player *row = &gOv002_Duel.players[self->player & 1];
        switch (row->hand[EFFECTS.dieAttempt].id) {
        case DARK_SCORPION_BURGLARS: self->targets[0] |= 1; break;
        case CLIFF_THE_TRAP_REMOVER: self->targets[0] |= 2; break;
        case DARK_SCORPION_CHICK_THE_YELLOW: self->targets[0] |= 4; break;
        case DARK_SCORPION_GORG_THE_STRONG: self->targets[0] |= 8; break;
        case DARK_SCORPION_MEANAE_THE_THORN: self->targets[0] |= 0x10; break;
        }
        Ov002_StartSpecialSummonAskPosition(self->player, &gOv002_Duel.players[self->player &
                1].hand[EFFECTS.dieAttempt], 1, 0);
        return 0x7f;
    }
    case 0x7c:
        Ov002_EndEventGroup();
        return 0;
    }
    return 0;
}
