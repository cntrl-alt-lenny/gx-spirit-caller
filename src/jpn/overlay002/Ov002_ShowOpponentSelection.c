#include "../game/ov002_prompt.h"
#include "../game/ov002_turn.h"

extern void Ov002_StripDialogColourCodes(char *destination, const char *text);
extern void Ov002_FormatText(char *destination, const char *format, const char *replacement);

void Ov002_ShowOpponentSelection(int player, const char *selection) {
    char message[0x100];
    char plainText[0x100];

    if (PLAYER_TYPE[player] != 0) {
        return;
    }
    Ov002_StripDialogColourCodes(plainText, selection);
    Ov002_FormatText(message, (const char *)0x108, plainText);
    Ov002_StartScreenCommand(SCREEN_PROMPT, PROMPT_MESSAGE, (int)message, 0);
}
