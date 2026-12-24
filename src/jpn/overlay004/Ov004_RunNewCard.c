/* JPN: cardObject is at 0x022112e8, 0x260 bytes earlier than in EUR. */
#include "ov004_card.h"

extern const Vec3 gOv004_NewCardPosition, gOv004_NewCardScale;
extern int Layer_GetTiles(int layer);            /* the tiles of a layer; the result is not used */
#define TURN_FRAME 32                           /* the back turns, and the card comes */

static inline int IsMessageOpen(void) {
    if (gOv004_Dialog.state) {
        return 1;
    }
    return 0;
}

/* The language decides whether the number or the name of the card comes first. */
int Ov004_RunNewCard(void) {
    char text[256];
    ConnectScene *scene = &gOv004_Scene;
    int count;
    int card;
    int light;
    int width;

    count = gSharedState.newCards;
    card = data_02104ccc.newCard;
    if (scene->fade) {
        return 0;
    }
    if (scene->frame >= 64 && IsMessageOpen() == 0) {
        scene->nextScreen = SCREEN_LIST;
        scene->step = STEP_LOOK;
        return 0;
    }
    if (scene->frame < TURN_FRAME) {
        light = scene->frame - 20;
        if (light < 0) {
            light = 0;
        }
    } else {
        light = 12;
        Ov004_ShowCard(card);
    }
    if (scene->frame == TURN_FRAME) {
        Text_InitArea(&gTextState, 26, 7);
        Layer_GetTiles(LAYER_DB_BG1);
        if (gSave.language) {
            char *format = GameText_Get(TEXT_CARDS_RECEIVED);
            char *name = Card_GetName(card);

            OS_SPrintf(text, format, count, name);
        } else {
            char *format = GameText_Get(TEXT_CARDS_RECEIVED);
            char *name = Card_GetName(card);

            OS_SPrintf(text, format, name, count);
        }
        Ov004_OpenDialog(&gOv004_Dialog, text, DIALOG_OK);
        Card_Give(card, count);
        gSharedState.newCards = 0;
        PLAY_SOUND(SOUND_GOT_IT);
    }
    Ov004_ReadNextPage();
    Ov004_UpdateDialog(&gOv004_Dialog);
    Ov004_DrawDialog(&gOv004_Dialog);
    width = scene->frame - TURN_FRAME;
    if (width < 0) {
        width = -width;
    }
    if (width > TURN_FRAMES) {
        width = TURN_FRAMES;
    }
    Ov004_DrawCardPicture(CARD_WIDTH(width));
    DrawCardFrame(&gOv004_NewCardPosition, &gOv004_NewCardScale);
    scene->frame++;
    NNS_G3dGlbFlushP();
    NNS_G3dGeFlushBuffer();
    REG_SWAP_BUFFERS = 0;
    G2x_SetBlendAlpha_(&REG_BLDCNT, PLANE_BG0, 0x3f, 16, 0);
    REG_DB_BG2OFS = SCROLL_Y((12 - light) * 4);
    G2x_SetBlendAlpha_(&REG_DB_BLDCNT, PLANE_BG2, 0x3f, light, 16 - light);
    return 0;
}
