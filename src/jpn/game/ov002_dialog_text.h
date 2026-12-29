#ifndef GAME_OV002_DIALOG_TEXT_H_
#define GAME_OV002_DIALOG_TEXT_H_

#include "../game/dialog_text.h"
/* Values below 0x20000 are dialogue numbers. Larger values point to text. */
#define DIALOG_ADDRESS_MASK 0xfffe0000

extern char gOv002_DialogLineBreak[4];
extern char gOv002_PromptLineBreak[4];
extern char gOv002_ChainReplyLineBreak[4];

void Ov002_AppendDialogText(char *destination, unsigned int text);
void Ov002_AppendDialogNumber(char *destination, int value);

void Ov002_CopyDialogText(char *destination, unsigned int text);
void Ov002_FormatDialogNumber(char *destination, const char *format, int value);
void Ov002_FormatText(char *destination, int format, const char *replacement);
int Ov002_GetEffectOptionMessage(int id, int index);
void Ov002_StripDialogColourCodes(char *destination, int text);

#endif /* GAME_OV002_DIALOG_TEXT_H_ */
