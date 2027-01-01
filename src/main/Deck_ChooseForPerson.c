#include "game/runtime_state.h"
#include "game/story_tables.h"

#include "game/deck.h"

/* The deck of a person in a phase of the story. A negative entry of the table selects a list
 * of decks, from which one is drawn at random; for some lists the chapter and part decide.
 * With `firstOnly` 1 it is always the first deck of the list.
 * gDeckPersonLists: lists one after another, each a count followed by that many deck numbers. */
int Deck_ChooseForPerson(int person, int phase, int chapter, int part, int firstOnly) {
    int number = gDeckByPersonPhase[person][phase];
    unsigned short listIndex;
    const unsigned short *list;
    int i;
    unsigned short count;

    if (number >= 0) {
        return number;
    }
    listIndex = -number;
    list = gDeckPersonLists;
    for (i = 0; i < listIndex; i++) {
        number = *list;
        list = list + 1;
        list = list + number;
    }
    count = *list;
    if (firstOnly == 1) {
        return list[1];
    }
    switch (listIndex) {
    default:
        return (list + rand() % count)[1];
    case 8:
    case 9:
        if (chapter == 4 && part == 7) {
            return list[2];
        }
        return list[1];
    case 10:
        if (chapter == 19 && part == 3) {
            return list[2];
        }
        return list[1];
    case 13:
        if (chapter == 22 && part == 1) {
            return list[2];
        }
        return list[1];
    case 21:
        if (chapter == 33) {
            if (part == 2) {
                return list[2];
            }
            if (part == 3) {
                return list[1];
            }
            if (part == 4) {
                return list[3];
            }
            return (list + rand() % count)[1];
        }
        return (list + rand() % count)[1];
    case 24:
        if (chapter == 23 && part >= 5) {
            return list[2];
        }
        return list[1];
    case 25:
        if (chapter > 32 || (chapter == 32 && part >= 3)) {
            return list[2];
        }
        return list[1];
    case 26:
        if (chapter > 8 || (chapter == 8 && part >= 3)) {
            return list[2];
        }
        return list[1];
    case 27:
        if (chapter >= 11) {
            return list[2];
        }
        return list[1];
    }
}
