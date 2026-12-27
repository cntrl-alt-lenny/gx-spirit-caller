#include "../game/deck.h"

extern int Duelist_GetPerson(int duelist);
extern int Duelist_GetDeckChapterTier(int chapter);      /* phase for deck selection */
extern int Story_GetChapter(void);
extern int Story_GetPart(void);

int Duelist_ChooseDeck(int duelist, int unused) {
    int person = Duelist_GetPerson(duelist);
    int phase, chapter, part;

    phase = Duelist_GetDeckChapterTier(Story_GetChapter());
    chapter = Story_GetChapter();
    part = Story_GetPart();
    return Deck_ChooseForPerson(person, phase, chapter, part, 0);
}
