#include "../game/ov002_summon.h"
#include "../game/ov002_prompt.h"

enum { SCREEN_PICK_TRIBUTE = 0x28, SCREEN_CANCEL_TRIBUTES = 0x29 };

extern int Ov002_AskYesNo(int text);
extern void Ov002_StartKind7LocalSelection(Ov002AiFilter filter);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_FilterLowLevelOpposingTribute(int player, int area, int index);
extern int Ov002_ChooseSummonTributes(void);
extern void Ov002_AiPickTarget(int player, int policy, Ov002AiFilter filter);

int Ov002_ChooseLowLevelOpposingTribute(void) {
    if (SUMMON.specialSummon) {
        switch (SUMMON.phase) {
        case 0:
            SUMMON.phase++;
        case 1:
            if (PLAYER_TYPE[SUMMON.player] == COMPUTER_PLAYER) {
                DUEL.dialogResult = 1;
            } else {
                Ov002_AskYesNo(1);
            }
            SUMMON.count = 0;
            SUMMON.phase++;
            return 0;
        case 2:
            if (DUEL.dialogResult == 0) {
                return -1;
            }
            if (PLAYER_TYPE[SUMMON.player] == COMPUTER_PLAYER) {
                Ov002_AiPickTarget(SUMMON.player, SUMMON.card, Ov002_FilterLowLevelOpposingTribute);
            } else {
                Ov002_StartKind7LocalSelection(Ov002_FilterLowLevelOpposingTribute);
            }
            SUMMON.phase++;
            return 0;
        case 3:
            if (Ov002_IsTargetPicked()) {
                int player = DUEL.selectedPlayer;
                int slot = DUEL.selectedArea + DUEL.selectedIndex;
                Ov002_StartScreenCommand(
                        SCREEN_PICK_TRIBUTE, player, slot, COPY(SLOT(player, slot).card));
                SUMMON.list[SUMMON.count++] = (u8)player | ((u8)slot << 8);
                SUMMON.phase++;
                SUMMON.savedCard = SUMMON.card;
                return 1;
            }
            Ov002_StartScreenCommand(SCREEN_CANCEL_TRIBUTES, 0, 0, 0);
            SUMMON.phase = 1;
            return 0;
        }
        return 0;
    }
    return Ov002_ChooseSummonTributes();
}
