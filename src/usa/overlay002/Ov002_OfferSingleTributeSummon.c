#include "game/ov002_choice_ids.h"
#include "../game/ov002_summon.h"

enum { NORMAL_SUMMON_MASK = 0x10, SET_MONSTER_MASK = 0x40 };
enum { CHOOSE_ONE = 11 };

extern int Ov002_GetNormalSummonOrSetMaskByMode(int player, int copy, int mode, int option);
extern int Ov002_AskYesNoAboutCard(int question, int copy);
extern int Ov002_ChooseSummonTributes(void);
extern void Ov002_ShowPrompt(int player, int text);

int Ov002_OfferSingleTributeSummon(void) {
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
                    Ov002_AskYesNoAboutCard(0x13f, SUMMON.copy);
                }
            } else {
                Ov002_ShowPrompt(SUMMON.player, MSG_CHOOSE_TRIBUTE);
                TURN.dialogResult = 1;
            }
        } else {
            TURN.dialogResult = 0;
        }
        gOv002_Summon_Phase.phase++;
        return 0;
    case 1:
        if (TURN.dialogResult) {

            SUMMON.savedCard = SUMMON.card;
            SUMMON.phase = CHOOSE_ONE;
        } else {
            SUMMON.savedCard = 0;
            SUMMON.phase = 0;
        }
    }
    return Ov002_ChooseSummonTributes();
}
