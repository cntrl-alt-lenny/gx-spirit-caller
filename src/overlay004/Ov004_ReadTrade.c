#include "ov004_card.h"

#define CARDS_X 15
#define CARD_STEP 23
#define CARD_WIDTH_PIXELS 20
#define ROW_TOP(row) ((row) != 0 ? 37 : 106)    /* 0: the player's own cards */

/* First each player chooses one of the other's cards. When both have chosen, both have to agree. */
void Ov004_ReadTrade(void) {
    ConnectScene *scene = &gOv004_Scene;
    int x, y, agreeX, agreeY;
    u16 packet;
    int oldRow, i, top, column, frames, cardsX;
    u16 keys;

    scene->pressed = 0;
    if (scene->fade != 0) {
        return;
    }
    if (scene->step != STEP_TRADE_AGREE) {
        oldRow = scene->cursorRow;
        if (Touch_IsHeld() != 0 || Touch_IsReleased() != 0) {
            Touch_GetPoint(&x, &y);
            if (x >= 224 && x < 250 && y >= 164 && y < 190) {
                scene->isReturnPressed = 1;
                if (Touch_IsReleased() != 0) {
                    Ov004_LeaveTrade();
                }
            }
            for (i = 0; i < PLAYERS; i++) {
                top = ROW_TOP(i);
                if (y >= top && y < top + 26 && x >= CARDS_X && x < 239) {
                    cardsX = x - CARDS_X;
                    if (cardsX % CARD_STEP < CARD_WIDTH_PIXELS) {
                        column = cardsX / CARD_STEP;
                        if (Touch_IsPressed() != 0 && i != PLAYER_SELF) {
                            if (scene->cursorRow ==
                                    (i == PLAYER_SELF ? TRADE_ROW_OWN : TRADE_ROW_THEIRS) &&
                                scene->cursorColumn == column && column < scene->cardCount[i]) {
                                scene->isCardPressed = 1;
                                Ov004_ChooseTradeCard();
                            }
                        }
                        scene->cursorRow = i == PLAYER_SELF ? TRADE_ROW_OWN : TRADE_ROW_THEIRS;
                        scene->cursorColumn = column;
                    } else {
                        scene->isCursorHidden = 1;
                    }
                }
            }
            if (y >= 137 && y < 157 && x >= 41 && x < 215) {
                scene->cursorRow = TRADE_ROW_BUTTON;
                scene->pressed = 1;
                if (Touch_IsReleased() != 0) {
                    Ov004_OpenTrunk();
                }
            }
        } else {
            keys = gKeys.pressed;
            if (keys & KEY_B) {
                scene->isReturnPressed = 1;
                Ov004_LeaveTrade();
            } else if (keys & KEY_X) {
                scene->pressed = 1;
                Ov004_OpenTrunk();
            } else if (keys & KEY_UP) {
                if (scene->cursorRow > TRADE_ROW_THEIRS) {
                    scene->cursorRow--;
                }
            } else if (keys & KEY_DOWN) {
                if (scene->cursorRow < TRADE_ROW_BUTTON) {
                    scene->cursorRow++;
                }
            } else {
                switch (scene->cursorRow) {
                case TRADE_ROW_THEIRS:
                    if (keys & KEY_A) {
                        if (scene->cursorColumn < scene->cardCount[PLAYER_OPPONENT]) {
                            scene->isCardPressed = 1;
                            Ov004_ChooseTradeCard();
                        }
                    } else if (keys & KEY_RIGHT) {
                        if (scene->cursorColumn < TRADE_CARDS - 1) {
                            scene->cursorColumn++;
                        }
                    } else if (keys & KEY_LEFT) {
                        if (scene->cursorColumn > 0) {
                            scene->cursorColumn--;
                        }
                    }
                    break;
                case TRADE_ROW_OWN:
                    if (keys & KEY_RIGHT) {
                        if (scene->cursorColumn < TRADE_CARDS - 1) {
                            scene->cursorColumn++;
                        }
                    } else if (keys & KEY_LEFT) {
                        if (scene->cursorColumn > 0) {
                            scene->cursorColumn--;
                        }
                    }
                    break;
                case TRADE_ROW_BUTTON:
                    if (keys & KEY_A) {
                        scene->pressed = 1;
                        Ov004_OpenTrunk();
                    }
                    break;
                }
            }
        }
        if ((oldRow > TRADE_ROW_THEIRS) != (scene->cursorRow > TRADE_ROW_THEIRS)) {
            Ov004_ShowTradeText(TRADE_HELP_TEXT(scene->cursorRow != TRADE_ROW_THEIRS));
        }
        Ov004_DarkenTradeRow(1);
    } else if (scene->hasAgreed[PLAYER_SELF] == 0) {
        if (Touch_IsHeld() != 0 || Touch_IsReleased() != 0) {
            Touch_GetPoint(&agreeX, &agreeY);
            for (i = 0; i < PLAYERS; i++) {
                top = ROW_TOP(i);
                if (agreeY >= top && agreeY < top + 26 && agreeX >= 118 && agreeX < 138) {
                    scene->cursorRow = i == PLAYER_SELF ? TRADE_ROW_OWN : TRADE_ROW_THEIRS;
                }
            }
            if (agreeY >= 137 && agreeY < 158) {
                if (agreeX >= 47 && agreeX < 123) {
                    scene->pressed = 1;
                    scene->cursorRow = TRADE_ROW_BUTTON;
                    if (Touch_IsReleased() != 0) {
                        Ov004_AgreeToTrade();
                    }
                }
                if (agreeX >= 132 && agreeX < 208) {
                    scene->isReturnPressed = 1;
                    scene->cursorRow = TRADE_ROW_BUTTON_2;
                    if (Touch_IsReleased() != 0) {
                        Ov004_RefuseTrade();
                    }
                }
            }
        } else {
            keys = gKeys.pressed;
            if (keys & KEY_A) {
                switch (scene->cursorRow) {
                case TRADE_ROW_BUTTON:
                    scene->pressed = 1;
                    Ov004_AgreeToTrade();
                    break;
                case TRADE_ROW_BUTTON_2:
                    scene->isReturnPressed = 1;
                    Ov004_RefuseTrade();
                    break;
                }
            } else if (keys & KEY_B) {
                scene->isReturnPressed = 1;
                scene->cursorRow = TRADE_ROW_BUTTON_2;
                Ov004_RefuseTrade();
            } else if (keys & KEY_UP) {
                scene->cursorRow =
                    scene->cursorRow > TRADE_ROW_OWN ? TRADE_ROW_OWN : TRADE_ROW_THEIRS;
            } else if (keys & KEY_DOWN) {
                scene->cursorRow += scene->cursorRow < TRADE_ROW_BUTTON_2 ? 1 : 0;
            } else if (keys & KEY_RIGHT) {
                if (scene->cursorRow == TRADE_ROW_BUTTON) {
                    scene->cursorRow = TRADE_ROW_BUTTON_2;
                }
            } else if (keys & KEY_LEFT) {
                if (scene->cursorRow == TRADE_ROW_BUTTON_2) {
                    scene->cursorRow = TRADE_ROW_BUTTON;
                }
            }
        }
    } else {
        frames = scene->hasAgreed[PLAYER_OPPONENT];
        if (scene->hasAgreed[PLAYER_SELF] <= frames) {
            frames = scene->hasAgreed[PLAYER_SELF];
        }
        if (Wireless_IsParent() != 0 && frames == TRADE_END_FRAMES) {
            packet = PACKET_TRADE_DONE;
            Wireless_Send(CHANNEL_TRADE, &packet, sizeof(packet));
        }
    }
    Ov004_ReadNextPage();
    Script_CountFrame();
}
