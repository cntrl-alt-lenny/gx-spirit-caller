#include "../game/ov002_summon.h"

enum { NORMAL_SUMMON_MASK = 0x10, SET_MONSTER_MASK = 0x40 };

extern int Ov002_GetNormalSummonOrSetMaskByMode(int player, int copy, int mode, int option);
extern int Ov002_AskYesNoAboutCard(int question, int copy);
extern void Ov002_QueueShowActiveCardEffects(int player, int cardId);
extern int Ov002_ChooseSummonTributes(void);

int Ov002_OfferBigEvolutionPill(void) {
    int actionMask;
    switch (SUMMON.phase) {
    case 0:
        actionMask = SUMMON.position ? SET_MONSTER_MASK : NORMAL_SUMMON_MASK;
        if ((actionMask & Ov002_GetNormalSummonOrSetMaskByMode(
                                  SUMMON.player, SUMMON.copy, 2, SUMMON.option)) > 0) {
            if ((actionMask & Ov002_GetNormalSummonOrSetMaskByMode(
                                      SUMMON.player, SUMMON.copy, 0, SUMMON.option)) > 0) {
                if (PLAYER_TYPE[SUMMON.player] == COMPUTER_PLAYER) {
                    DUEL.dialogResult = 1;
                } else {
                    Ov002_AskYesNoAboutCard(0x72, SUMMON.copy);
                }
            } else {
                DUEL.dialogResult = 1;
            }
            data_ov002_022cd238.phase++;
            return 0;
        }
        break;
    case 1:
        if (DUEL.dialogResult) {
            SUMMON.count = 0;
            SUMMON.savedCard = BIG_EVOLUTION_PILL;
            Ov002_QueueShowActiveCardEffects(SUMMON.player, BIG_EVOLUTION_PILL);
            return 1;
        }
        SUMMON.phase = 0;
        break;
    }
    return Ov002_ChooseSummonTributes();
}
