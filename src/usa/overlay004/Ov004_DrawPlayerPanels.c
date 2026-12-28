#include "../game/ov004_core.h"

#define PANEL_SPEED 16
#define PANEL_OUT 256

/* Draws the two panels on the upper screen and slides them in: the player's from the left, the
 * opponent's from the right. The name stays, as the baseline mentions it. */
void Ov004_DrawPlayerPanels(void) {
    ConnectScene *scene = &gOv004_Scene;

    if (scene->panelSlide[PLAYER_SELF] != 0) {
        int x;
        Sprite portrait;

        if (scene->panelSlide[PLAYER_SELF] < PANEL_OUT) {
            scene->panelSlide[PLAYER_SELF] += PANEL_SPEED;
        }
        x = scene->panelSlide[PLAYER_SELF];
        if (x < 0) {
            x = -x;
        }
        x = 4 - (PANEL_OUT - x);
        Ov004_DrawSprite(&scene->upperSprites, ENGINE_MAIN, x, 31, 1, 0);
        portrait.attr01 = ATTR01_PORTRAIT | ATTR01_Y(34) | ATTR01_X(x + 4);
        portrait.attr2 = ATTR2_PALETTE(2) | 0x28;
        *SpriteList_Add(ENGINE_MAIN, 0) = portrait;
        Ov004_DrawPanelText(x + 58, 35, 0);
        Ov004_DrawPanelText(x + 58, 51, 2);
    }
    if (scene->panelSlide[PLAYER_OPPONENT] != 0) {
        int x;
        Sprite portrait;

        if (scene->panelSlide[PLAYER_OPPONENT] < PANEL_OUT) {
            scene->panelSlide[PLAYER_OPPONENT] += PANEL_SPEED;
        }
        x = scene->panelSlide[PLAYER_OPPONENT];
        if (x < 0) {
            x = -x;
        }
        x = 310 - x;
        Ov004_DrawSprite(&scene->upperSprites, ENGINE_MAIN, x, 74, 1, 1);
        portrait.attr01 = ATTR01_PORTRAIT | ATTR01_Y(77) | ATTR01_X(x + 146);
        portrait.attr2 = ATTR2_PALETTE(2) | 0x48;
        *SpriteList_Add(ENGINE_MAIN, 0) = portrait;
        Ov004_DrawPanelText(x + 12, 87, 1);
        Ov004_DrawPanelText(x + 12, 104, 3);
    }
}
