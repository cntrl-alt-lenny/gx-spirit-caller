#include "../game/ov002_duel_info.h"
#include "../game/ov002_command.h"
#include "../game/card_data.h"
#include "../game/ov002_dialog_text.h"
#include "../game/ov002_display_commands.h"
#include "../game/ov002_prompt.h"

extern char gOv002_PromptLineBreak[];

void Ov002_CommandShowPrompt(void) {
    char prompt[256], question[256];
    int messageId = COMMAND.b;
    int cardId = COMMAND.c;

    if (COMMAND_QUEUE.step == 0) {
        COMMAND_QUEUE.step++;
        if (messageId >= 0xa9 && messageId <= 0xcb) {
            Ov002_CopyDialogText(prompt, messageId);
            Ov002_AppendDialogText(prompt, (unsigned int)gOv002_PromptLineBreak);
            Ov002_AppendDialogText(prompt, 0xcc);
            Ov002_AskForReply((int)prompt, 3);
        } else if (messageId == 0x8c) {
            Ov002_FormatText(question, messageId, Card_GetName(cardId));
            Ov002_AskYesNo((int)question);
        } else {
            Ov002_ShowPrompt(gOv002_DuelInfo.localPlayer, messageId);
        }
    }
    if (Ov002_IsPromptBusy() == 0) {
        COMMAND_QUEUE.active = 0;
    }
}
