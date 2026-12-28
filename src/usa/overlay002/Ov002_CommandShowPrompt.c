#include "../game/ov002_command.h"

extern char gOv002_PromptLineBreak[];
extern int gOv002_DuelInfo[];
extern char *Card_GetName(int id);
extern void Ov002_ShowPrompt(int player, int text);
extern int Ov002_AskYesNo(int text);
extern int Ov002_AskForReply(int text, int replyMode);
extern int Ov002_IsPromptBusy(void);
extern void Ov002_CopyDialogText(char *destination, unsigned int text);
extern void Ov002_AppendDialogText(char *destination, unsigned int text);
extern void Ov002_FormatText(char *destination, int format, const char *replacement);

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
            Ov002_ShowPrompt(gOv002_DuelInfo[1], messageId);
        }
    }
    if (Ov002_IsPromptBusy() == 0) {
        COMMAND_QUEUE.active = 0;
    }
}
