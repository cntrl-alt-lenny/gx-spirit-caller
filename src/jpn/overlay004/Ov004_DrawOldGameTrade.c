/* JPN: sprites is at 0x02211230, 0x260 bytes earlier than in EUR. */
#include "ov004_card.h"

extern const Vec3 gOv004_OldGameCardPosition, gOv004_OldGameCardScale;
#define MAX_POINTS 9999999
typedef struct {
    u16 pad00[WAVES_LEFT];
    u16 left[WAVES_RIGHT - WAVES_LEFT], right[6];
} WavesMap;                             /* one row of the map */

/* The player's points, and the card that comes down from the other screen. */
int Ov004_DrawOldGameTrade(void) {
    ConnectScene *scene = &gOv004_Scene;
    int returnFrame, x, points, frames;
    SpriteSheet *sheet;
    struct {
        u16 attr0, attr1, attr2;
    } card;
    int left, right, phase, row, column, offset;
    u16 entry;

    returnFrame = Ov004_ReadOldGameTradeReturn();
    sheet = &gOv004_Scene.sprites;
    Ov004_DrawSprite(sheet, ENGINE_SUB, 8, 9, 2, 13);
    Ov004_DrawSprite(sheet, ENGINE_SUB, 10, 10, 2, 14);
    x = 113;
    points = gSave.points;
    if (points > MAX_POINTS) {
        points = MAX_POINTS;
    }
    Ov004_DrawSprite(&scene->sprites, ENGINE_SUB, x, 9, 2, 25);
    x -= 14;
    do {
        Ov004_DrawSprite(&scene->sprites, ENGINE_SUB, x, 9, 2, points % 10 + 15);
        points /= 10;
        x -= 11;
    } while (points > 0);

    frames = scene->hasAgreed[PLAYER_OPPONENT];
    if (scene->hasAgreed[PLAYER_SELF] <= frames) {
        frames = scene->hasAgreed[PLAYER_SELF];
    }
    if (frames == TRADE_FRAMES) {
        PLAY_SOUND(SOUND_GOT_IT);
    }
    if (frames >= TRADE_FRAMES) {
        frames = TRADE_FRAMES;
    }
    if (frames > 1) {
        int y = frames * 90 / TRADE_FRAMES;
        int tile = ((scene->selectedCard[PLAYER_OPPONENT] + TRADE_CARDS) * 0x400 +
                    TRADE_CARD_PICTURES) / 128;

        *(u32 *)&card = ATTR01_32X32 | ATTR01_256_COLOURS | ATTR01_X(112) | ATTR01_Y(y);
        card.attr2 = ATTR2_PALETTE(2) | ATTR2_PRIORITY(3) | tile;
        MIi_CpuCopy16(&card, SpriteList_Add(ENGINE_SUB, 0), SPRITE_SIZE);
    }
    Ov004_DrawSprite(&scene->sprites, ENGINE_SUB, 224, 164, 1, returnFrame);
    if (func_0202c95c() != 0) {
        int width = FX(1);

        if (scene->step == STEP_TRADE_AGREE) {
            int agreed = scene->hasAgreed[PLAYER_OPPONENT];

            if (scene->hasAgreed[PLAYER_SELF] <= agreed) {
                agreed = scene->hasAgreed[PLAYER_SELF];
            }
            width = agreed - TRADE_FRAMES / 2;
            if (width < 0) {
                width = -width;
            }
            if (width > TURN_FRAMES) {
                width = TURN_FRAMES;
            }
            width = CARD_WIDTH(width);
        }
        Ov004_DrawCardPicture(width);
        DrawCardFrame(&gOv004_OldGameCardPosition, &gOv004_OldGameCardScale);
        if (CardText_HasMore() != 0) {
            Ov004_DrawSprite(&scene->sprites, ENGINE_SUB, 227, 0, 0, (scene->pressedPart == 1) + 2);
        }
    } else {
        DrawSignal();
    }

    left = 0;
    phase = (scene->frame / 20) % 12;
    right = 0;
    if (phase >= 3 && phase < 6) {
        left = phase - 2;
    }
    if (phase >= 9 && phase < 12) {
        right = phase - 8;
    }
    for (row = 0; row < 4; row++) {
        offset = MAP_AT(0, row);
        for (column = 0; column < 4; column++) {
            if (left) {
                entry = scene->windowMap[0][(left - 1) * 4 + offset + column];
            } else {
                entry = scene->upperMap[WAVES_LEFT + offset + column];
            }
            ((WavesMap *)((u16 *)G2_GetBG3ScrPtr() + offset))->left[column] = entry;
            if (right) {
                entry = scene->windowMap[1][(right - 1) * 4 + offset + column];
            } else {
                entry = scene->upperMap[WAVES_RIGHT + offset + column];
            }
            ((WavesMap *)((u16 *)G2_GetBG3ScrPtr() + offset))->right[column] = entry;
        }
    }
    return func_02021bd4();
}
