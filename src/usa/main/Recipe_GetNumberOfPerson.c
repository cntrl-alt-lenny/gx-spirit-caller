#include "../game/deck.h"
#include "../game/story_tables.h"

/* Recipe_GetNumberOfPerson: u16 lookup table[arg]. */

unsigned int Recipe_GetNumberOfPerson(int person) {
    return gRecipeNumberByPerson[person];
}
