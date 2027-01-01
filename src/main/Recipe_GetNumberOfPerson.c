#include "game/deck.h"
#include "game/story_tables.h"

/* The built-in recipe of a person, counted from 1; 0 for none. */
unsigned int Recipe_GetNumberOfPerson(int person) {
    return gRecipeNumberByPerson[person];
}
