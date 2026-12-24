#include "../game/ov003_core.h"

#define SLIDE_FRAMES 16
#define WINDOW_EDGE(timer) (((timer) * 8 + 128) & 255)
/* The stars of duels won: tiles on BG1. */
#define STAR_TILES 0x3400

/* The game itself, one step after the other. Returns 1 at the end. */
int Ov003_PlayJanken(Janken *janken) {
    JankenData *data = &gOv003_SceneState;
    BackgroundLoad load;
    u16 message[2];
    u16 doneMessage;
    int i;

    switch (janken->step) {
    case STEP_SLIDE_IN:
        janken->timer++;
        REG_BG1OFS = SCROLL_X((janken->timer - SLIDE_FRAMES) * 16);
        REG_BG2OFS = SCROLL_X((janken->timer - SLIDE_FRAMES) * 16);
        REG_DB_BG1OFS = SCROLL_X((janken->timer - SLIDE_FRAMES) * 16);
        REG_DB_BG2OFS = SCROLL_X((janken->timer - SLIDE_FRAMES) * 16);
        janken->figureX += 16;
        REG_WIN0H = WINDOW_EDGE(janken->timer);
        REG_WIN0V = 192;
        REG_DB_WIN0H = WINDOW_EDGE(janken->timer);
        REG_DB_WIN0V = 192;
        if (janken->timer >= SLIDE_FRAMES) {
            janken->timer = 0;
            janken->step = STEP_START;
            REG_DISPCNT &= ~WINDOWS_MASK;
            REG_DB_DISPCNT &= ~WINDOWS_MASK;
            REG_WIN0H = 0;
            REG_WIN0V = 0;
            REG_DB_WIN0H = 0;
            REG_DB_WIN0V = 0;
        }
        break;
    case STEP_START:
        switch (data_02103fcc.firstPlayer) {
        case FIRST_PLAYER_PLAYER_SAYS:
            data->result = 1;
            janken->step = STEP_ORDER_IN;
            break;
        case FIRST_PLAYER_OPPONENT_SAYS:
            data->result = -1;
            janken->step = STEP_ORDER_IN;
            break;
        default:
            janken->step = STEP_COINS_IN;
            break;
        }
        func_0201d428(&load);
        load.file = func_02006bf0(gOv003_PathKatiBosi, 4, 0);
        load.tileOffset = STAR_TILES;
        load.paletteOffset = 0x80;
        if (data_02104b60[data_02103fcc.player] != 0) {
            load.layer = LAYER_DB_BG1;
            func_0201e564(&load);
        }
        if (data_02104b60[1 - data_02103fcc.player] != 0) {
            load.layer = LAYER_BG1;
            func_0201e564(&load);
            /* The file is only freed here, not when the opponent has won nothing yet. */
            Task_Invoke(load.file);
        }
        break;
    case STEP_COINS_IN:
        if (++janken->timer >= SLIDE_FRAMES) {
            janken->step = STEP_CHOOSE_HAND;
            janken->timer = 0;
        }
        break;
    case STEP_CHOOSE_HAND:
        if (Ov003_ChooseHand(janken)) {
            PLAY_SOUND(SOUND_DECIDE);
            janken->step = STEP_HAND_CHOSEN;
            janken->timer = 0;
        }
        break;
    case STEP_HAND_CHOSEN:
        janken->timer += (janken->timer < 256) * 8;
        if (janken->timer >= 256) {
            if (func_02034734() != LINK_NONE) {
                message[0] = MESSAGE_HAND;
                message[1] = data->playerHand;
                func_02034838(MESSAGE_CHANNEL, message, sizeof(message));
            }
            janken->step = STEP_COIN_TO_EDGE;
            janken->timer = 0;
        }
        break;
    case STEP_COIN_TO_EDGE:
        if (func_02034734() != LINK_NONE && data->handReceived == 0) {
            break;
        }
        janken->timer++;
        if (janken->timer == 16 || janken->timer == 32) {
            janken->phase++;
        }
        if (janken->phase >= 2) {
            janken->step = STEP_TURN_COIN;
            janken->timer = 0;
            janken->phase = 0;
        }
        break;
    case STEP_TURN_COIN:
        if (janken->timer == 0) {
            if (func_02034734() != LINK_NONE) {
                if (data->handReceived) {
                    /* The hand is there. */
                } else {
                    break;
                }
            } else {
                /* The computer: a second try when the hands are equal, so a draw is rare. */
                data->opponentHand = func_020a9828() % HANDS;
                if (data->playerHand == data->opponentHand) {
                    data->opponentHand = func_020a9828() % HANDS;
                }
            }
            data->result = (data->opponentHand - data->playerHand + 7) % HANDS - 1;
            data->order = data->result < 0;
            func_0207fc00(janken->coins[SIDE_OPPONENT].coin
                .sprites[data->opponentHand + COIN_TURN_TO_HAND]);
        }
        janken->timer += (janken->timer < 256) * 8;
        if (janken->timer >= 256) {
            data->handReceived = 0;
            janken->step = STEP_RESULT;
            janken->timer = 0;
            /* The next set of coins each time. */
            for (i = 0; i < SIDES; i++, janken = (Janken *)((char *)janken + sizeof(CoinSet))) {
                func_0207fc00(janken->coins[0].shine.sprites[0]);
            }
        }
        break;
    case STEP_RESULT:
        if (janken->timer == 0 && data->result != 0) {
            PLAY_SOUND(SOUND_COIN);
        }
        janken->timer += (janken->timer < 256) * 8;
        if (janken->timer >= 256) {
            switch (data->result) {
            case 0:
                janken->step = STEP_DRAW;
                func_0207fc00(janken->coins[SIDE_OPPONENT].coin
                    .sprites[data->opponentHand + COIN_TURN_BACK]);
                break;
            case -1:
            case 1:
                janken->step = STEP_COIN_OUT;
                janken->hand = 0;
                break;
            }
            janken->timer = 0;
        }
        break;
    case STEP_DRAW:
        janken->timer++;
        if (janken->timer == 16 || janken->timer == 32 || janken->timer == 48) {
            janken->phase++;
        }
        if (janken->phase >= 3) {
            func_0207fc00(janken->clock.sprites[CLOCK_DIGITS]);
            func_0207fc00(janken->clock.sprites[CLOCK_RED_DIGITS]);
            janken->step = STEP_CHOOSE_HAND;
            janken->timer = 0;
            janken->phase = 0;
        }
        break;
    case STEP_COIN_OUT:
        janken->timer += janken->timer < SLIDE_FRAMES;
        if (janken->timer >= SLIDE_FRAMES) {
            janken->step = STEP_ORDER_IN;
            janken->timer = 0;
        }
        break;
    case STEP_ORDER_IN:
        janken->timer += janken->timer < SLIDE_FRAMES;
        if (janken->timer >= SLIDE_FRAMES) {
            func_0207fc00(janken->clock.sprites[CLOCK_DIGITS]);
            func_0207fc00(janken->clock.sprites[CLOCK_RED_DIGITS]);
            janken->step = STEP_CHOOSE_ORDER;
            janken->timer = 0;
        }
        break;
    case STEP_CHOOSE_ORDER:
        if (Ov003_ChooseOrder(janken)) {
            Ov003_SendOrder(janken, data->order, 1);
            janken->step = STEP_ORDER_CHOSEN;
            janken->timer = 0;
        }
        break;
    case STEP_ORDER_CHOSEN:
        janken->timer++;
        if (janken->timer == 16 || janken->timer == 32) {
            janken->phase++;
        }
        if (janken->phase >= 2) {
            janken->step = STEP_WAIT;
            janken->timer = 0;
            janken->phase = 0;
        }
        break;
    case STEP_WAIT:
        if (janken->timer == 0) {
            if (func_02034734() == LINK_NONE) {
                data->opponentDone = 1;
            } else {
                doneMessage = MESSAGE_DONE;
                func_02034838(MESSAGE_CHANNEL, &doneMessage, sizeof(doneMessage));
            }
        }
        janken->timer += (janken->timer < 256) * 4;
        if (janken->timer >= 256 && data->opponentDone) {
            janken->step = STEP_FLASH;
            janken->timer = 0;
        }
        break;
    case STEP_FLASH:
        if (janken->timer == 0) {
            PLAY_SOUND(SOUND_ZONE2);
        }
        janken->timer += janken->timer < 32;
        GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, (32 - janken->timer) >> 1);
        GXx_SetMasterBrightness_(REG_DB_MASTER_BRIGHT, (32 - janken->timer) >> 1);
        if (janken->timer >= 32) {
            GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, 0);
            GXx_SetMasterBrightness_(REG_DB_MASTER_BRIGHT, 0);
            janken->step = STEP_END;
            janken->timer = 0;
        }
        break;
    case STEP_END:
        janken->timer += janken->timer < 64;
        if (janken->timer >= 64) {
            janken->timer = 0;
            return 1;
        }
        break;
    }
    return 0;
}
