#ifndef GAME_OV002_PROMPT_H_
#define GAME_OV002_PROMPT_H_

#include "game/types.h"
#include "ov002_screen.h"

/* A prompt takes the mode, the text or message number and the options. */
#include "ov002_screen_command.h"
#include "ov002_effect.h"

void Ov002_AskBetweenDieRolls(int text, u32 count, u32 rollMask);
void Ov002_AskForAttribute(int text, u32 low, u32 high);
void Ov002_AskForCardPosition(int text, u32 copy, u32 faceUp);
int Ov002_AskForCoinChoice(int text);
int Ov002_AskForDieFaces(int text, int count);
int Ov002_AskForMonsterType(int text, int typeMask);
void Ov002_AskForNumber(int text, int secondText, int minimum, int maximum);
int Ov002_AskForNumberWithStep(int text, int secondText, int minimum, int maximum, int step);
int Ov002_AskForPhase(int phases);
int Ov002_AskForReply(int text, int replyMode);
int Ov002_AskFromFourOptions(int text, int first, int second, int third, int fourth, u32 flags);
int Ov002_AskYesNo(int text);
int Ov002_AskYesNoAboutCard(int question, int copy);
int Ov002_ChooseMonsterType(Ov002Effect *effect, Ov002Effect *unusedPrevious);
void Ov002_FormatEventReplyPrompt(char *prompt);
int Ov002_IsPromptBusy(void);
void Ov002_ShowFieldTargetPrompt(Ov002Effect *self, Ov002Effect *unused1);
int Ov002_ShowHandCardPrompt(int text);
void Ov002_ShowOpponentSelection(int player, int selection);
/* Posts the prompt, unless gOv002_PlayerTypes has a value other than 0 for the player. */
void Ov002_ShowPrompt(int player, int text);
/* Opens prompt mode 11. It does not wait for the result command; Ov002_RunDuelResultStep does. */
int Ov002_ShowResultPrompt(void);
int Ov002_ShowRitualTributePrompt(int text, int level);
void Ov002_StartSlotSelection(int player, int selectionCard, int filter);

#endif /* GAME_OV002_PROMPT_H_ */
