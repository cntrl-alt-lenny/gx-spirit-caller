extern unsigned int gSave_Recipes[][2];       /* gSave.recipes */
extern void Recipe_DoNothing(void);

int Recipe_IsAvailable(int group, int index) {
    Recipe_DoNothing();
    return (gSave_Recipes[group][index / 32] >> (index % 32)) & 1;
}
