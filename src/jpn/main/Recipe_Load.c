/* Group zero holds saved recipes. The built-in deck table counts from one. */
#include <nitro/mi.h>
#include <runtime/string.h>
#include "../game/deck.h"
#include "../game/save_io.h"

extern void Recipe_DoNothing(void);
extern int Save_ReadRecipe(int slot, NamedDeck *recipe);
extern char *Recipe_GetDeckName(int recipe);
extern const char *Recipe_GetDeckFile(int recipe);

int Recipe_Load(int group, int index, NamedDeck *recipe) {
    Recipe_DoNothing();
    switch (group) {
    case 0:
        return Save_ReadRecipe(index, recipe);
    case 1:
        MI_CpuFill8(recipe, 0, sizeof(*recipe));
        recipe->language = SAVE_STATE.data.language;
        strcpy(recipe->name, Recipe_GetDeckName(index + 1));
        return Deck_Load(&recipe->deck, Recipe_GetDeckFile(index + 1));
    default:
        return 0;
    }
}
