#include "../game/duelist.h"
#include "../game/story_chapters.h"
#include "../game/system_calls.h"
#include "../game/deck.h"

/* Duelist_GetDeckChapterTier  phase for deck selection */

int Duelist_ChooseDeck(int duelist, int unused) {
    int person = Duelist_GetPerson(duelist);
    int phase, chapter, part;

    phase = Duelist_GetDeckChapterTier(Story_GetChapter());
    chapter = Story_GetChapter();
    part = Story_GetPart();
    return Deck_ChooseForPerson(person, phase, chapter, part, 0);
}
