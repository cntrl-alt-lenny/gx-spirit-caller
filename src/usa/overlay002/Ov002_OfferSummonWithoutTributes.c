#include "../game/ov002_summon.h"

enum { NORMAL_SUMMON_MASK = 0x10, SET_MONSTER_MASK = 0x40 };

extern int Ov002_GetNormalSummonOrSetMaskByMode(int player, int copy, int mode, int option);
extern int Ov002_AskYesNoAboutCard(int question, int copy);
extern int Ov002_ChooseSummonTributes(void);

int Ov002_OfferSummonWithoutTributes(void) {
    int actionMask;
    switch (SUMMON.phase) {
    case 0:
        actionMask = SUMMON.position ? SET_MONSTER_MASK : NORMAL_SUMMON_MASK;
        if ((actionMask & Ov002_GetNormalSummonOrSetMaskByMode(
                                  SUMMON.player, SUMMON.copy, 2, SUMMON.option)) > 0) {
            if ((actionMask & Ov002_GetNormalSummonOrSetMaskByMode(
                                      SUMMON.player, SUMMON.copy, 0, SUMMON.option)) > 0) {
                if (PLAYER_TYPE[SUMMON.player] == COMPUTER_PLAYER) {
                    TURN.dialogResult = 1;
                } else {
                    Ov002_AskYesNoAboutCard(0x72, SUMMON.copy);
                }
            } else {
                TURN.dialogResult = 1;
            }
        } else {
            TURN.dialogResult = 0;
        }
        data_ov002_022cd238.phase++;
        return 0;
    case 1:
        if (TURN.dialogResult) {
            SUMMON.count = 0;
            SUMMON.savedCard = SUMMON.card;
            return 1;
        }
        SUMMON.phase = 0;
    }
    return Ov002_ChooseSummonTributes();
}
