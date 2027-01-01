#include "game/ov004_trade_transforms.h"
#include "ov004_card.h"

#define IS_BLINK_ON(frames) (((frames) & ~0x1b) != 0)

/* Two rows of cards; when both have chosen, only the two cards, which change places. */
void Ov004_DrawTrade(void) {
    ConnectScene *scene = &gOv004_Scene;
    struct {
        u32 attr01;
        u16 attr2;
    } card, chosenCard;
    int i, x, slotX;
    u32 attr01;
    int first, player, y, width, tile, phase, left, right, row, column;
    u16 entry;

    if (scene->step != STEP_TRADE_AGREE) {
        for (player = 0, first = 0; player < PLAYERS; player++, first += TRADE_CARDS) {
            int *count;

            y = TRADE_ROW_TOP(player);
            count = (int *)scene + (u32)player + SCENE_WORD(cardCount);
            attr01 = (u8)(y - 3) | ATTR01_32X32 | ATTR01_256_COLOURS;
            /* The picture is 20 pixels wide in the middle of a sprite of 32. */
            for (i = 0, x = TRADE_CARDS_X - 6, slotX = TRADE_CARDS_X; i < TRADE_CARDS;
                 x += TRADE_CARD_STEP, slotX += TRADE_CARD_STEP, i++) {
                if (i < *count) {
                    card.attr01 = attr01 | ATTR01_X(x);
                    card.attr2 = (((i + first) * 0x400 + TRADE_CARD_PICTURES) / 128) |
                                 ATTR2_PALETTE(2) | ATTR2_PRIORITY(1);
                    MIi_CpuCopy16(&card, SpriteList_Add(ENGINE_SUB, 0), SPRITE_SIZE);
                } else {
                    Ov004_DrawSprite(&scene->sprites, ENGINE_SUB, slotX, y, 0, player + 6);
                }
            }
            if (*count != 0 && scene->hasSelected[1 - player] != 0 &&
                IS_BLINK_ON(scene->hasSelected[1 - player])) {
                Ov004_DrawSprite(&scene->sprites, ENGINE_SUB,
                                 scene->selectedCard[player] * TRADE_CARD_STEP + TRADE_CARDS_X,
                                 y + 2, 0, 4);
            }
            if (scene->hasSelected[player] != 0) {
                Ov004_DrawSprite(&scene->sprites, ENGINE_SUB, player ? 90 : 143,
                                 player ? 8 : 163, 0, 5);
            }
        }
        if (scene->isCursorHidden == 0) {
            switch (scene->cursorRow) {
            case TRADE_ROW_THEIRS:
                Ov004_DrawTradeCursor(scene->cursorColumn * TRADE_CARD_STEP + TRADE_CARDS_X,
                                      TRADE_TOP_THEIRS, TRADE_CARD_WIDTH, TRADE_CARD_HEIGHT);
                if (scene->cursorColumn < scene->cardCount[PLAYER_OPPONENT]) {
                    Ov004_ShowCard(scene->cards[PLAYER_OPPONENT][scene->cursorColumn]);
                } else {
                    Ov004_ShowCard(0);
                }
                break;
            case TRADE_ROW_OWN:
                Ov004_DrawTradeCursor(scene->cursorColumn * TRADE_CARD_STEP + TRADE_CARDS_X,
                                      TRADE_TOP_OWN, TRADE_CARD_WIDTH, TRADE_CARD_HEIGHT);
                if (scene->cursorColumn < scene->cardCount[PLAYER_SELF]) {
                    Ov004_ShowCard(scene->cards[PLAYER_SELF][scene->cursorColumn]);
                } else {
                    Ov004_ShowCard(0);
                }
                break;
            case TRADE_ROW_BUTTON:
                Ov004_DrawTradeCursor(41, 137, 174, 21);
                break;
            }
        }
        Ov004_DrawSprite(&scene->sprites, ENGINE_SUB, 41, 137, 0, (scene->pressed == 1) + 8);
        Ov004_DrawTradeText(32, 141, 0);
        Ov004_DrawAnimation(&scene->sprites, ENGINE_SUB, 10, 81, 0,
                            (scene->cursorRow == TRADE_ROW_THEIRS) + 1);
        Ov004_DrawAnimation(&scene->sprites, ENGINE_SUB, 231, 81, 0,
                            (scene->cursorRow == TRADE_ROW_THEIRS) + 1);
        NNS_G2dTickCellAnimation(scene->sprites.sprites[1], ONE_FRAME);
        NNS_G2dTickCellAnimation(scene->sprites.sprites[2], ONE_FRAME);
        Ov004_DrawSprite(&scene->sprites, ENGINE_SUB, 224, 164, 0, scene->isReturnPressed == 1);
    } else {
        int first;
        int *cards;
        int player;
        int *selected;
        int frames;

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
        for (player = 0, first = 0, cards = (int *)scene; player < PLAYERS;
             first += TRADE_CARDS, cards += TRADE_CARDS, player++) {
            int down;

            down = player ? frames : TRADE_FRAMES - frames;
            y = ((TRADE_FRAMES - down) * TRADE_TOP_THEIRS + down * TRADE_TOP_OWN) / TRADE_FRAMES;
            selected = (int *)scene + (u32)player + SCENE_WORD(selectedCard);
            width = (first + scene->selectedCard[(u32)player]) * 0x400 + TRADE_CARD_PICTURES;
            chosenCard.attr01 = (u8)(y - 3) | ATTR01_32X32 | ATTR01_256_COLOURS |
                                ATTR01_X(TRADE_CHOSEN_X - 6);
            chosenCard.attr2 = width / 128 | ATTR2_PALETTE(2) | ATTR2_PRIORITY(2);
            MIi_CpuCopy16(&chosenCard, SpriteList_Add(ENGINE_SUB, 0), SPRITE_SIZE);
            if (scene->isCursorHidden == 0 && scene->cursorRow == (player == PLAYER_SELF)) {
                Ov004_DrawTradeCursor(TRADE_CHOSEN_X, y, TRADE_CARD_WIDTH, TRADE_CARD_HEIGHT);
                if (frames == 0) {
                    Ov004_ShowCard(((ConnectScene *)cards)->cards[0][*selected]);
                }
            }
            if (scene->hasAgreed[player] != 0) {
                Ov004_DrawSprite(&scene->sprites, ENGINE_SUB, player ? 90 : 143,
                                 player ? 8 : 163, 0, 5);
            }
        }
        if (scene->isCursorHidden == 0) {
            switch (scene->cursorRow) {
            case TRADE_ROW_BUTTON:
                Ov004_DrawTradeCursor(47, 137, 74, 21);
                break;
            case TRADE_ROW_BUTTON_2:
                Ov004_DrawTradeCursor(132, 137, 74, 21);
                break;
            }
        }
        if (frames != 0 && frames < TRADE_FRAMES / 2) {
            Ov004_ShowCard(scene->cards[PLAYER_SELF][scene->selectedCard[PLAYER_SELF]]);
        } else if (frames != 0) {
            Ov004_ShowCard(scene->cards[PLAYER_OPPONENT][scene->selectedCard[PLAYER_OPPONENT]]);
        }
        Ov004_DrawAnimation(&scene->sprites, ENGINE_SUB, 10, 81, 0, 1);
        Ov004_DrawAnimation(&scene->sprites, ENGINE_SUB, 231, 81, 0, 1);
        NNS_G2dTickCellAnimation(scene->sprites.sprites[1], ONE_FRAME);
        NNS_G2dTickCellAnimation(scene->sprites.sprites[2], ONE_FRAME);
        Ov004_DrawSprite(&scene->sprites, ENGINE_SUB, 47, 137, 3, (scene->pressed == 1) + 10);
        Ov004_DrawSprite(&scene->sprites, ENGINE_SUB, 132, 137, 3,
                         (scene->isReturnPressed == 1) + 10);
    }
    if (CardText_IsVisible() != 0) {
        width = FX(1);
        if (scene->step == STEP_TRADE_AGREE) {
            int frames = scene->hasAgreed[PLAYER_OPPONENT];

            if (scene->hasAgreed[PLAYER_SELF] <= frames) {
                frames = scene->hasAgreed[PLAYER_SELF];
            }
            width = frames - TRADE_FRAMES / 2;
            if (width < 0) {
                width = -width;
            }
            if (width > TURN_FRAMES) {
                width = TURN_FRAMES;
            }
            width = CARD_WIDTH(width);
        }
        Ov004_DrawCardTextAndPicture(width);
        DrawCardFrame(&gOv004_TradeCardBaseScale, &gOv004_TradeCardBasePosition);
        if (CardText_HasMore() != 0) {
            Ov004_DrawSprite(&scene->sprites, ENGINE_SUB, 227, 0, 0, (scene->pressedPart == 1) + 2);
        }
    } else {
        DrawSignal();
    }
    phase = (scene->frame / 20) % 12;
    left = 0;
    right = 0;
    if (phase >= 3 && phase < 6) {
        left = phase - 2;
    }
    if (phase >= 9 && phase < 12) {
        right = phase - 8;
    }
    for (row = 0; row < 4; row++) {
        for (column = 0; column < 4; column++) {
            if (left != 0) {
                entry = scene->windowMap[0][(left - 1) * 4 + row * MAP_COLUMNS + column];
            } else {
                entry = scene->upperMap[WAVES_LEFT + row * MAP_COLUMNS + column];
            }
            ((u16 *)G2_GetBG3ScrPtr() + row * MAP_COLUMNS + column)[WAVES_LEFT] = entry;
            if (right != 0) {
                entry = scene->windowMap[1][(right - 1) * 4 + row * MAP_COLUMNS + column];
            } else {
                entry = scene->upperMap[WAVES_RIGHT + row * MAP_COLUMNS + column];
            }
            ((u16 *)G2_GetBG3ScrPtr() + row * MAP_COLUMNS + column)[WAVES_RIGHT] = entry;
        }
    }
    Script_ReturnOneStub();
}
