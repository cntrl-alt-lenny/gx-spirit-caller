#include "../game/ov002_prompt.h"
#include "../game/ov002_list.h"

enum { CHOSEN_WORD = 2, COUNT_WORD = 3 };

int Ov002_AskFromFourOptions(int text, int first, int second, int third, int fourth, u32 flags) {
    int values[4] = {first, second, third, fourth};
    int i;
    ((int *)&CARD_LIST)[COUNT_WORD] = 0;
    for (i = 0; i < 4; i++) {
        LIST_CARDS[i].id = values[i];
        LIST_CARDS[i].marked = flags >> i;
        ((int *)&CARD_LIST)[COUNT_WORD] += values[i] != 0;
    }
    ((int *)&CARD_LIST)[CHOSEN_WORD] = 0;
    return Ov002_StartScreenCommand(SCREEN_PROMPT, PROMPT_OPTIONS, text, 0);
}
