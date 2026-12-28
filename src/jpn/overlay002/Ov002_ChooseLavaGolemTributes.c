#include "../game/ov002_summon.h"
#include "../game/ov002_prompt.h"

enum { SCREEN_PICK_TRIBUTE = 0x28, SCREEN_CANCEL_TRIBUTES = 0x29 };

extern int Ov002_AskYesNo(int text);
extern void Ov002_StartKind7LocalSelection(Ov002AiFilter filter);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_FilterLavaGolemTribute(int player, int area, int index);
extern void Ov002_AiPickTarget(int player, int policy, Ov002AiFilter filter);

extern void Ov002_FormatDialogNumber(char *destination, const char *format, int value);

int Ov002_ChooseLavaGolemTributes(void) {
    char prompt[256];
    int player, slot;
    switch (SUMMON.phase) {
    case 0:
        SUMMON.phase++;
    case 1:
        if (PLAYER_TYPE[SUMMON.player] == COMPUTER_PLAYER) {
            DUEL.dialogResult = 1;
        } else {
            Ov002_FormatDialogNumber(prompt, (const char *)2, 2);
            Ov002_AskYesNo((int)prompt);
        }
        SUMMON.count = 0;
        SUMMON.phase++;
        return 0;
    case 2:
        if (DUEL.dialogResult == 0) {
            return -1;
        }
    case 4:
        if (PLAYER_TYPE[SUMMON.player] == COMPUTER_PLAYER) {
            Ov002_AiPickTarget(SUMMON.player, SUMMON.card, Ov002_FilterLavaGolemTribute);
        } else {
            Ov002_StartKind7LocalSelection(Ov002_FilterLavaGolemTribute);
        }
        SUMMON.phase++;
        return 0;
    case 3:
    case 5:
        if (Ov002_IsTargetPicked() != 0) {
            player = DUEL.selectedPlayer;
            slot = DUEL.selectedArea + DUEL.selectedIndex;
            Ov002_StartScreenCommand(
                    SCREEN_PICK_TRIBUTE, player, slot, COPY(SLOT(player, slot).card));
            SUMMON.list[SUMMON.count++] = (u8)player | ((u8)slot << 8);
            SUMMON.phase++;
            return 0;
        }
        Ov002_StartScreenCommand(SCREEN_CANCEL_TRIBUTES, 0, 0, 0);
        SUMMON.phase = 1;
        return 0;
    case 6:
        SUMMON.savedCard = SUMMON.card;
        return 1;
    }
    return 0;
}
