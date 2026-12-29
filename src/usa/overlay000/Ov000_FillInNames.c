/* A copy of a text with names in the place of the tags for the player, two cards and a pack. */
#include <runtime/string.h>
#include <runtime/string_compare.h>

#include "../game/ov000_story.h"

/* Game text: the name for a player whose own one is in another language */
#define TEXT_PLAYER 0x33

/* The lengths exclude the zeroes that align the next tag to a word. */
#define PLAYER_NAME_TAG 13
#define OWN_CARD_TAG 9
#define YOUR_CARD_TAG 10
#define YOUR_PACK_TAG 10

char *Ov000_FillInNames(char *text) {
    ScriptWork *work = SysWork_GetStoryEvent();
    char *copy = Memory_AllocForGroup(Ov000_GetTextLength2(text) + 0x80, -4, 0);
    char *name;
    int from, to;

    copy[0] = 0;
    from = to = 0;
    while (text[from]) {
        switch (text[from]) {
        case 'P':
            if (!strncmp((u8 *)&text[from], (u8 *)"PLAYER_NAME()\0\0", PLAYER_NAME_TAG)) {
                if (gSave.nameLanguage == gSave.language) {
                    name = gSave_Name;
                } else {
                    name = GameText_Get(TEXT_PLAYER);
                }
                strcpy(copy + to, name);
                to += Ov000_GetTextLength2(name);
                from += PLAYER_NAME_TAG;
                continue;
            }
            break;
        case 'O':
            if (!strncmp((u8 *)&text[from], (u8 *)"OWNCARD()\0\0", OWN_CARD_TAG)) {
                CardData_Load(gSave.language);
                name = Card_GetName(work->ownCard);
                strcpy(copy + to, name);
                to += Ov000_GetTextLength2(name);
                from += OWN_CARD_TAG;
                CardData_Free();
                continue;
            }
            break;
        case 'Y':
            if (!strncmp((u8 *)&text[from], (u8 *)"YOURCARD()\0", YOUR_CARD_TAG)) {
                CardData_Load(gSave.language);
                name = Card_GetName(work->yourCard);
                strcpy(copy + to, name);
                to += Ov000_GetTextLength2(name);
                from += YOUR_CARD_TAG;
                CardData_Free();
                continue;
            }
            if (!strncmp((u8 *)&text[from], (u8 *)"YOURPACK()\0", YOUR_PACK_TAG)) {
                PackText_LoadNames(gSave.language);
                name = PackText_GetName(work->yourPack);
                strcpy(copy + to, name);
                to += Ov000_GetTextLength2(name);
                from += YOUR_PACK_TAG;
                PackText_Free();
                continue;
            }
            break;
        }
        copy[to++] = text[from++];
    }
    copy[to] = 0;
    return copy;
}
