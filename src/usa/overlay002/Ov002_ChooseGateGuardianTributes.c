#include "../game/ov002_summon.h"
#include "../game/ov002_prompt.h"

enum { SCREEN_PICK_TRIBUTE = 0x28 };

extern char *Card_GetName(int id);
extern void Ov002_FormatText(char *destination, int format, const char *replacement);
extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_StartKind7LocalSelection(Ov002AiFilter filter);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_FilterGateGuardianTribute(int player, int area, int index);
extern void Ov002_AiPickTarget(int player, int policy, Ov002AiFilter filter);

int Ov002_ChooseGateGuardianTributes(void) {
    char message[256];
    switch (SUMMON.phase) {
    case 0:
        if (PLAYER_TYPE[SUMMON.player] == COMPUTER_PLAYER) {
            Ov002_AiPickTarget(SUMMON.player, SUMMON.card, Ov002_FilterGateGuardianTribute);
        } else {
            Ov002_FormatText(message, 0xd2, Card_GetName(SUMMON.count + SANGA_OF_THE_THUNDER));
            Ov002_ShowPrompt(SUMMON.player, (int)message);
            Ov002_StartKind7LocalSelection(Ov002_FilterGateGuardianTribute);
        }
        SUMMON.phase++;
        return 0;
    case 1:
        if (Ov002_IsTargetPicked()) {
            int player = DUEL.selectedPlayer;
            int slot = DUEL.selectedArea + DUEL.selectedIndex;
            Ov002_StartScreenCommand(
                    SCREEN_PICK_TRIBUTE, player, slot, COPY(SLOT(player, slot).card));
            SUMMON.list[SUMMON.count] = (u8)player | ((u8)slot << 8);
            if (++SUMMON.count >= 3) {
                return 1;
            }
            SUMMON.phase--;
            return 0;
        }
        return -1;
    }
    return 0;
}
