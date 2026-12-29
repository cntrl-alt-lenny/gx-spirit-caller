#include "../game/ov002_prompt.h"
#include "../game/ov002_turn.h"
#include "../game/card_data.h"
#include "../game/ov002_dialog_text.h"

int Ov002_AskYesNoAboutCard(int question, int copy) {
    char prompt[256];
    Ov002CardRecord *record = &DUEL.records[copy];
    char *name = Card_GetName(record->id);

    Ov002_FormatText(prompt, question, name);
    return Ov002_StartScreenCommand(SCREEN_PROMPT, PROMPT_YES_NO, (int)prompt, copy);
}
