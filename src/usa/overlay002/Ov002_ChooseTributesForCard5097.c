#include "../game/ov002_summon.h"
#include "../game/ov002_prompt.h"

enum { SCREEN_PICK_TRIBUTE = 0x28, SCREEN_CANCEL_TRIBUTES = 0x29 };

enum { GRAND_TIKI_ELDER = 0x13e5, MELCHID_THE_FOUR_FACE_BEAST = 0x13e7 };

extern char *Card_GetName(int id);
extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_StartKind7LocalSelection(Ov002AiFilter filter);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_FilterTributeForCard5097(int player, int area, int index);
extern void Ov002_AiPickTarget(int player, int policy, Ov002AiFilter filter);

extern void Ov002_FormatText(char *destination, int format, const char *replacement);

int Ov002_ChooseTributesForCard5097(void) {
    char message[256], templateText[256];
    int player, slot, offset;
    Ov002Slot *entries;
    Ov002Slot *entry;

    switch (SUMMON.phase) {
    case 0:
        if (PLAYER_TYPE[SUMMON.player] == COMPUTER_PLAYER) {
            Ov002_AiPickTarget(SUMMON.player, SUMMON.card, Ov002_FilterTributeForCard5097);
        } else {
            Ov002_FormatText(templateText, 0xda, Card_GetName(GRAND_TIKI_ELDER));
            Ov002_FormatText(message, (int)templateText, Card_GetName(MELCHID_THE_FOUR_FACE_BEAST));
            Ov002_ShowPrompt(SUMMON.player, (int)message);
            Ov002_StartKind7LocalSelection(Ov002_FilterTributeForCard5097);
        }
        gOv002_Summon_Phase.phase++;
        return 0;
    case 1:
        if (Ov002_IsTargetPicked() == 0) {
            return -1;
        }
        player = DUEL.selectedPlayer;
        slot = DUEL.selectedArea;
        offset = DUEL.selectedIndex;
        entries = DUEL.players[player & 1].slots;
        slot = slot + offset;
        entry = &entries[slot];
        Ov002_StartScreenCommand(SCREEN_PICK_TRIBUTE, player, slot, COPY(entry->card));
        SUMMON.count = 1;
        SUMMON.list[0] = (u8)player | ((u8)slot << 8);
        gOv002_Summon_Phase.phase++;
        return 0;
    case 2:
        if (PLAYER_TYPE[SUMMON.player] == COMPUTER_PLAYER) {
            Ov002_AiPickTarget(SUMMON.player, SUMMON.card, Ov002_FilterTributeForCard5097);
        } else {
            Ov002_ShowPrompt(SUMMON.player, 4);
            Ov002_StartKind7LocalSelection(Ov002_FilterTributeForCard5097);
        }
        gOv002_Summon_Phase.phase++;
        return 0;
    case 3:
        if (Ov002_IsTargetPicked() != 0) {
            player = DUEL.selectedPlayer;
            slot = DUEL.selectedArea;
            offset = DUEL.selectedIndex;
            entries = DUEL.players[player & 1].slots;
            slot = slot + offset;
            entry = &entries[slot];
            Ov002_StartScreenCommand(SCREEN_PICK_TRIBUTE, player, slot, COPY(entry->card));
            SUMMON.count = 2;
            SUMMON.list[1] = (u8)player | ((u8)slot << 8);
            return 1;
        }
        SUMMON.phase = 0;
        Ov002_StartScreenCommand(SCREEN_CANCEL_TRIBUTES, 0, 0, 0);
        return 0;
    }
    return 0;
}
