#include "../game/ov014_core.h"

/* Every player can use these titles from the start: "Amateur" to "OCG Expert". */
#define TITLE_AMATEUR 38
#define TITLE_SELF_PROCLAIMED_EXPERT 39
#define TITLE_SLIFER_RED_STUDENT 40
#define TITLE_GAME_EXPERT 41
#define TITLE_OCG_EXPERT 42

/* Frees the sprites of the menu. If the character is finished, saves the looks and the name, and
 * gives the player the first titles, clothes and disk. */
int Ov014_FinishMenu(CharaMakeMenu *menu) {
    REG_DISPCNT &= ~PLANES_MASK;
    REG_DB_DISPCNT &= ~PLANES_MASK;
    if (menu->sprites.files[0] != 0) {
        SpriteSet_Free(menu->sprites.animationBank, &menu->sprites.sprite, menu->sprites.files);
        menu->sprites.files[1] = 0;
        menu->sprites.files[0] = 0;
    }
    if (menu->toKeyboard == 0) {
        /* In the looks the titles count from 1. */
        gSave.looks = Ov014_GetLooks(&gOv014_Player)
            | (TITLE_SLIFER_RED_STUDENT + 1) << LOOKS_TITLE_SHIFT;
        strcpy(gSave.name, menu->name);
        gSave.nameLanguage = gSave.language;
        PlayerTitle_Unlock(TITLE_AMATEUR);
        PlayerTitle_Unlock(TITLE_SELF_PROCLAIMED_EXPERT);
        PlayerTitle_Unlock(TITLE_SLIFER_RED_STUDENT);
        PlayerTitle_Unlock(TITLE_GAME_EXPERT);
        PlayerTitle_Unlock(TITLE_OCG_EXPERT);
        gSave.newTitle = 0;
        gSave.clothesAndDisks |= 1 << 16;   /* the first disk */
        gSave.clothesAndDisks |= 1;         /* the first clothes */
    }
    return 1;
}
