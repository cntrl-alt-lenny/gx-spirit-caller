#include "../game/save_io.h"

extern unsigned int data_02105ad0[];
extern int Save_ReadRecipe(int slot, void *recipe);

void Save_FindRecipes(void) {
    unsigned int *available;
    int i;
    char recipe[0x124];

    available = data_02105ad0;
    i = 0;
    available[1] = 0;
    available[0] = 0;
    for (; i < SAVE_RECIPES; i++) {
        if (Save_ReadRecipe(i, recipe)) {
            available[i / 32] |= 1u << (i % 32);
        }
    }
}
