#include "ov004_card.h"

/* The same as IsDialogOpen of ov004_core.h. */
static inline int IsTradeDialogOpen(void) {
    int isOpen = 0;

    if (gOv004_Dialog.state != DIALOG_CLOSED) {
        isOpen = 1;
    }
    return isOpen;
}

static inline void SwapBuffers(int mode) {
    REG_SWAP_BUFFERS = mode;
}

/* One frame of the trade. With a console with the old game, the other's card is paid for with
 * points. */
int Ov004_RunTrade(void) {
    u16 oldGameCards[2 + TRADE_CARDS];
    u16 cards[2 + TRADE_CARDS];
    u16 packet;
    ConnectScene *scene;
    int count, i, frames;
    u32 price;

    scene = &gOv004_Scene;
    scene->isCardChosen = -1;
    scene->pressed = scene->isReturnPressed = -1;
    scene->pressedPart = 0;
    if (Wireless_IsConnected() == 0) {
        scene->nextScreen = SCREEN_LIST;
        scene->step = STEP_RESTART;
        scene->transition = 0;
        scene->slide = 0;
        if (IsTradeDialogOpen()) {
            Ov004_CloseDialog(&gOv004_Dialog);
        }
        if (gOv004_Scene.isOldGame != 0) {
            Ov004_UpdateDialog(&gOv004_Dialog);
            Ov004_ReadNextPage();
            Script_CountFrame();
            Ov004_DrawOldGameTrade();
            Ov004_DrawDialogButtons(&gOv004_Dialog);
            NNS_G3dGlbFlushP();
            NNS_G3dGeFlushBuffer();
            SwapBuffers(0);
            return 0;
        }
    } else if (gOv004_Scene.isOldGame != 0) {
        if (Ov004_ReadOldGameTradePacket() == 0 && Wireless_IsBusy() == 0) {
            switch (scene->step) {
            case STEP_TRADE:
                if (scene->hasSelected[PLAYER_SELF] != 0) {
                    ++scene->hasSelected[PLAYER_SELF];
                }
                if (scene->hasSelected[PLAYER_OPPONENT] != 0) {
                    ++scene->hasSelected[PLAYER_OPPONENT];
                }
                if (scene->hasSelected[PLAYER_SELF] > DECISION_FRAMES &&
                    scene->hasSelected[PLAYER_OPPONENT] > DECISION_FRAMES) {
                    scene->hasAgreed[PLAYER_OPPONENT] = 0;
                    scene->hasAgreed[PLAYER_SELF] = 0;
                    ++scene->step;
                }
                break;
            case STEP_TRADE_AGREE:
                if ((u32)(gOv004_Dialog.state != DIALOG_CLOSED) == 0) {
                    /* Not CHOICE_NO; a comparison does not match. */
                    if (CHOICE_NO - gOv004_Dialog.choice) {
                        price = OLD_GAME_PRICE(
                            scene->cards[PLAYER_OPPONENT][scene->selectedCard[PLAYER_OPPONENT]]);
                        if (price <= gSave.points) {
                            Ov004_AgreeToTrade();
                        } else {
                            Ov004_OpenDialog(&gOv004_Dialog, GameText_Get(TEXT_OLD_GAME_HELP),
                                             DIALOG_AT_ONCE);
                            Ov004_RefuseTrade();
                            Ov004_ShowCard(0);
                        }
                    } else {
                        Ov004_OpenDialog(&gOv004_Dialog, GameText_Get(TEXT_OLD_GAME_HELP),
                                         DIALOG_AT_ONCE);
                        Ov004_RefuseTrade();
                        Ov004_ShowCard(0);
                    }
                }
                break;
            case STEP_TRADE_PAID:
                if (scene->hasAgreed[PLAYER_SELF] != 0) {
                    ++scene->hasAgreed[PLAYER_SELF];
                }
                if (scene->hasAgreed[PLAYER_OPPONENT] != 0) {
                    ++scene->hasAgreed[PLAYER_OPPONENT];
                }
                if (scene->hasAgreed[PLAYER_SELF] != 0) {
                    frames = scene->hasAgreed[PLAYER_OPPONENT];
                    if (scene->hasAgreed[PLAYER_SELF] <= frames) {
                        frames = scene->hasAgreed[PLAYER_SELF];
                    }
                    if (Wireless_IsParent() != 0 && frames == TRADE_END_FRAMES) {
                        packet = PACKET_TRADE_DONE;
                        Wireless_Send(CHANNEL_TRADE, &packet, sizeof(packet));
                    }
                }
                break;
            case STEP_TRADE_START:
                count = scene->cardCount[PLAYER_SELF];
                if (count != 0) {
                    oldGameCards[0] = PACKET_TRADE_CARDS;
                    oldGameCards[1] = count;
                    for (i = 0; i < count; i++) {
                        oldGameCards[i + 2] = scene->cards[PLAYER_SELF][i];
                    }
                    Wireless_Send(CHANNEL_TRADE, oldGameCards, sizeof(oldGameCards));
                }
                scene->step = STEP_TRADE;
                break;
            }
        }
        Ov004_UpdateDialog(&gOv004_Dialog);
        Ov004_ReadNextPage();
        Script_CountFrame();
        Ov004_DrawOldGameTrade();
        Ov004_DrawDialogButtons(&gOv004_Dialog);
        NNS_G3dGlbFlushP();
        NNS_G3dGeFlushBuffer();
        SwapBuffers(0);
        return 0;
    } else {
        if (Ov004_ReadTradePacket() == 0 && Wireless_IsBusy() == 0) {
            switch (scene->step) {
            case STEP_TRADE:
                if (scene->hasSelected[PLAYER_SELF] != 0) {
                    ++scene->hasSelected[PLAYER_SELF];
                }
                if (scene->hasSelected[PLAYER_OPPONENT] != 0) {
                    ++scene->hasSelected[PLAYER_OPPONENT];
                }
                Ov004_ReadTrade();
                if (scene->hasSelected[PLAYER_SELF] > DECISION_FRAMES &&
                    scene->hasSelected[PLAYER_OPPONENT] > DECISION_FRAMES) {
                    Ov004_ShowTradeButtons(1);
                    scene->hasAgreed[PLAYER_OPPONENT] = 0;
                    scene->hasAgreed[PLAYER_SELF] = 0;
                    ++scene->step;
                    Ov004_DarkenTradeRow(0);
                    Ov004_ShowTradeText(TEXT_AGREE_TO_TRADE);
                }
                break;
            case STEP_TRADE_AGREE:
                if (scene->hasAgreed[PLAYER_SELF] != 0) {
                    ++scene->hasAgreed[PLAYER_SELF];
                }
                if (scene->hasAgreed[PLAYER_OPPONENT] != 0) {
                    ++scene->hasAgreed[PLAYER_OPPONENT];
                }
                Ov004_ReadTrade();
                break;
            case STEP_TRADE_START:
                count = scene->cardCount[PLAYER_SELF];
                if (count != 0) {
                    cards[0] = PACKET_TRADE_CARDS;
                    cards[1] = count;
                    for (i = 0; i < count; i++) {
                        cards[i + 2] = scene->cards[PLAYER_SELF][i];
                    }
                    Wireless_Send(CHANNEL_TRADE, cards, sizeof(cards));
                }
                scene->step = STEP_TRADE;
                break;
            }
        }
    }
    Ov004_DrawTrade();
    Ov004_PulsePalette(DB_OBJ_PALETTE(1) + 12, &scene->cursorPalette[12], 4, 0x00600100);
    NNS_G3dGlbFlushP();
    NNS_G3dGeFlushBuffer();
    SwapBuffers(0);
    return 0;
}
