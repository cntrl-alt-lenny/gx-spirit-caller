#include "../game/ov002_command.h"

extern char data_ov002_022ca8b4[];
extern int data_ov002_022cd65c[];
extern char *Card_GetName(int id);
extern void Ov002_ShowPrompt(int player, int text);
extern int Ov002_AskYesNo(int text);
extern int func_ov002_021ae3c0(int text, int replyMode);
extern int Ov002_IsPromptBusy(void);
extern void Ov002_CopyDialogText(void *destination, unsigned int text);
extern void Ov002_AppendDialogText(void *destination, unsigned int text);
extern void Ov002_FormatText(char *destination, const char *format, const char *replacement);

void Ov002_CommandShowPrompt(void) {
    char prompt[256], question[256];
    int messageId = COMMAND.b;
    int cardId = COMMAND.c;

    if (COMMAND_QUEUE.step == 0) {
        COMMAND_QUEUE.step++;
        if (messageId >= 0xa9 && messageId <= 0xcb) {
            Ov002_CopyDialogText(prompt, messageId);
            Ov002_AppendDialogText(prompt, (unsigned int)data_ov002_022ca8b4);
            Ov002_AppendDialogText(prompt, 0xcc);
            func_ov002_021ae3c0((int)prompt, 3);
        } else if (messageId == 0x8c) {
            Ov002_FormatText(question, (const char *)messageId, Card_GetName(cardId));
            Ov002_AskYesNo((int)question);
        } else {
            Ov002_ShowPrompt(data_ov002_022cd65c[1], messageId);
        }
    }
    if (Ov002_IsPromptBusy() == 0) {
        COMMAND_QUEUE.active = 0;
    }
}
