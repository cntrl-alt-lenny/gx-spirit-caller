/* Chapter 33. Three duels at the Spirit Gates. A win only counts if the opponent has special
 * summoned Uria, Hamon or Raviel in it; if not, the duel comes again. */
#include "game/story_chapters.h"
#include "game/story_events.h"
#include "game/system_calls.h"

void Story_HandleChapter33(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();

    if (system->chapterEnabled == 0) {
        return;
    }
    switch (system->part) {
    case 1:
        if (SysWork_GetPlace() != PLACE_ON_MAP(MAP_SPIRIT_GATES)) {
            return;
        }
        event->chapterScript = CHAPTER_SCRIPT(33, 1, 0);
        if (system->keepStoryDay == 0) {
            SysWork_SetPlace(0);
        }
        SysWork_ClearMusic();
        return;
    case 2:
        switch (system->partStep) {
        case 1:
            system->partStep = 4;
            /* fallthrough */
        case 4:
            if (SysWork_GetPlace() != PLACE_ON_MAP(MAP_SPIRIT_GATES)) {
                return;
            }
            event->chapterScript = CHAPTER_SCRIPT(33, 2, 0);
            system->storyChosen = 1;
            return;
        case 3:
            if (system->storyChosen != 0) {
                return;
            }
            if (SysWork_GetDuelResult() == RESULT_WON) {
                /* Duel_RunScene clears this flag before each duel. */
                if (Duel_DidOpponentSummonUriaHamonOrRaviel() != 0) {
                    event->chapterScript = CHAPTER_SCRIPT(33, 2, 1);
                    return;
                }
                event->chapterScript = CHAPTER_SCRIPT(33, 2, 4);
                if (system->keepStoryDay != 0) {
                    return;
                }
                system->part = 2;
                system->partStep = 6;
                return;
            } else {
                event->chapterScript = CHAPTER_SCRIPT(33, 2, 2);
                return;
            }
        case 5:
            event->chapterScript = CHAPTER_SCRIPT(33, 2, 5);
            return;
        case 2:
            event->chapterScript = CHAPTER_SCRIPT(33, 2, 3);
            if (system->keepStoryDay != 0) {
                return;
            }
            SysWork_SetPlace(0);
            return;
        }
        break;
    case 3:
        switch (system->partStep) {
        case 1:
            system->partStep = 4;
            /* fallthrough */
        case 4:
            if (SysWork_GetPlace() != PLACE_ON_MAP(MAP_SPIRIT_GATES)) {
                return;
            }
            event->chapterScript = CHAPTER_SCRIPT(33, 3, 0);
            system->storyChosen = 1;
            return;
        case 3:
            if (system->storyChosen != 0) {
                return;
            }
            if (SysWork_GetDuelResult() == RESULT_WON) {
                if (Duel_DidOpponentSummonUriaHamonOrRaviel() != 0) {
                    event->chapterScript = CHAPTER_SCRIPT(33, 3, 1);
                    return;
                }
                event->chapterScript = CHAPTER_SCRIPT(33, 3, 4);
                if (system->keepStoryDay != 0) {
                    return;
                }
                system->part = 3;
                system->partStep = 6;
                return;
            } else {
                event->chapterScript = CHAPTER_SCRIPT(33, 3, 2);
                return;
            }
        case 5:
            /* part 2: so in the original */
            event->chapterScript = CHAPTER_SCRIPT(33, 2, 5);
            return;
        case 2:
            event->chapterScript = CHAPTER_SCRIPT(33, 3, 3);
            if (system->keepStoryDay != 0) {
                return;
            }
            SysWork_SetPlace(0);
            return;
        }
        break;
    case 4:
        switch (system->partStep) {
        case 1:
            system->partStep = 4;
            /* fallthrough */
        case 4:
            if (SysWork_GetPlace() != PLACE_ON_MAP(MAP_SPIRIT_GATES)) {
                return;
            }
            event->chapterScript = CHAPTER_SCRIPT(33, 4, 0);
            system->storyChosen = 1;
            return;
        case 3:
            if (system->storyChosen != 0) {
                return;
            }
            if (SysWork_GetDuelResult() == RESULT_WON) {
                if (Duel_DidOpponentSummonUriaHamonOrRaviel() != 0) {
                    event->chapterScript = CHAPTER_SCRIPT(33, 4, 1);
                    return;
                }
                event->chapterScript = CHAPTER_SCRIPT(33, 4, 4);
                if (system->keepStoryDay != 0) {
                    return;
                }
                system->part = 4;
                system->partStep = 6;
                return;
            } else {
                event->chapterScript = CHAPTER_SCRIPT(33, 4, 2);
                return;
            }
        case 5:
            /* part 2: so in the original */
            event->chapterScript = CHAPTER_SCRIPT(33, 2, 5);
            return;
        case 2:
            event->chapterScript = CHAPTER_SCRIPT(33, 4, 3);
            SysWork_MarkStoryDay();
            system->staysUp = 0;
            MapPlace_Close(MAP_SPIRIT_GATES);
            return;
        }
        break;
    }
}
