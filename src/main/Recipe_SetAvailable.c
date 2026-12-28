extern unsigned int gSave_Recipes[][2];       /* gSave.recipes */
extern void Recipe_DoNothing(void);

void Recipe_SetAvailable(int group, int index, int available) {
    unsigned int *bits;

    bits = gSave_Recipes[group];
    Recipe_DoNothing();
    bits[index / 32] = (bits[index / 32] & ~(1 << (index % 32))) | (available << (index % 32));
}
