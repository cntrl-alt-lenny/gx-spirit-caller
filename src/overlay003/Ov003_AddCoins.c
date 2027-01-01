#include "game/ov003_core.h"

#define ADD_COIN(sprite, frame, x, y, order) \
    Ov003_AddSprite(janken, engine, sprite, frame, x, y, order, 0, COIN_PICTURE, COIN_COLOURS)
#define ADD_CURSOR(sprite, x) \
    Ov003_AddSprite(janken, engine, sprite, -1, x, COIN_Y, 0, 0, CURSOR_PICTURE, CURSOR_COLOURS)

/* The set of coins of a side: the loops go through the sides with a pointer that moves one set on,
 * so that coins[0] is the one of this side. */
#define NEXT_SET(set) ((Janken *)((char *)(set) + sizeof(CoinSet)))

/* The three coins are at hand + COIN_HAND, but the opponent's are all COIN_BACK. */
#define NEXT_COIN(coin) \
    if ((coin) != COIN_BACK) { \
        (coin)++; \
    }

#define COIN_OUT_X 280
#define COIN_WAY (COIN_Y - COIN_EDGE_Y)

/* The coins in all steps. The opponent's cursor jumps about until the hand is known. */
void Ov003_AddCoins(Janken *janken) {
    int engine, cursor3, hand3, side2, side3, side4, way8, way, cursor, hand;
    JankenData *data = &gOv003_SceneState;

    switch (janken->step) {
    case STEP_COINS_IN: {
        int coin, i;
        Janken *set = janken;
        int x;

        for (side2 = 0; side2 < SIDES; side2++, set = NEXT_SET(set)) {
            if (side2 == SIDE_PLAYER) {
                engine = ENGINE_SUB;
                coin = COIN_HAND;
            } else {
                engine = ENGINE_MAIN;
                coin = COIN_BACK;
            }
            for (i = 0, x = COIN_X(0) - 24; i < HANDS; i++) {
                ADD_COIN(set->coins[0].coin.sprites[coin], 0,
                    COIN_OUT_X - janken->timer * (COIN_OUT_X - 24 - x) / 16, COIN_Y, 0);
                NEXT_COIN(coin)
                x += COIN_X(1) - COIN_X(0);
            }
        }
        break;
    }
    case STEP_CHOOSE_HAND: {
        int i;
        Janken *set = janken;
        int x, engine, coin;

        for (side3 = 0; side3 < SIDES; side3++, set = NEXT_SET(set)) {
            if (side3 == SIDE_PLAYER) {
                hand3 = janken->hand;
                engine = ENGINE_SUB;
                cursor3 = COIN_CURSOR_BLUE;
                coin = COIN_HAND;
            } else {
                coin = COIN_BACK;
                cursor3 = coin;                     /* COIN_CURSOR_RED */
                engine = ENGINE_MAIN;
                if (gSharedState.frame % 30 == 0) {
                    janken->opponentHand = rand() % HANDS;
                }
                hand3 = janken->opponentHand;
            }
            for (i = 0, x = COIN_X(0); i < HANDS; i++) {
                ADD_COIN(set->coins[0].coin.sprites[coin], 0, x, COIN_Y, 1);
                NEXT_COIN(coin)
                x += COIN_X(1) - COIN_X(0);
            }
            ADD_CURSOR(set->coins[0].cursor.sprites[cursor3], COIN_X(hand3));
        }
        break;
    }
    case STEP_HAND_CHOSEN: {
        int i;
        Janken *set = janken;
        int x, engine, coin;

        for (side4 = 0; side4 < SIDES; side4++, set = NEXT_SET(set)) {
            if (side4 == SIDE_PLAYER) {
                hand = janken->hand;
                engine = ENGINE_SUB;
                coin = COIN_HAND;
                cursor = COIN_CURSOR_BLUE_CHOSEN;
            } else {
                hand = janken->opponentHand;
                engine = ENGINE_MAIN;
                cursor = COIN_CURSOR_RED_CHOSEN;
                coin = COIN_BACK;
                if (Link_GetKind() != LINK_NONE && data->handReceived == 0) {
                    cursor = COIN_CURSOR_RED;
                    if (gSharedState.frame % 30 == 0) {
                        janken->opponentHand = rand() % HANDS;
                    }
                    hand = janken->opponentHand;
                }
            }
            for (i = 0, x = COIN_X(0); i < HANDS; i++) {
                ADD_COIN(set->coins[0].coin.sprites[coin], 0, x, COIN_Y, 1);
                NEXT_COIN(coin)
                x += COIN_X(1) - COIN_X(0);
            }
            ADD_CURSOR(set->coins[0].cursor.sprites[cursor], COIN_X(hand));
        }
        break;
    }
    case STEP_COIN_TO_EDGE: {
        int side, i;
        Janken *set = janken;

        for (side = 0; side < SIDES; side++, set = NEXT_SET(set)) {
            if (Link_GetKind() != LINK_NONE && data->handReceived == 0) {
                /* Still waiting. This returns after the player's side: the opponent's coins are
                 * not drawn. */
                int i, engine, coin, x;
                Janken *waitingSet;
                int handX, cursor, hand;

                if (side == SIDE_PLAYER) {
                    hand = janken->hand;
                    engine = ENGINE_SUB;
                    coin = COIN_HAND;
                    cursor = COIN_CURSOR_BLUE_CHOSEN;
                } else {
                    coin = COIN_BACK;
                    cursor = COIN_CURSOR_RED;
                    engine = ENGINE_MAIN;
                    if (gSharedState.frame % 30 == 0) {
                        janken->opponentHand = rand() % HANDS;
                    }
                    hand = janken->opponentHand;
                }
                handX = COIN_X(hand);
                waitingSet = (Janken *)((char *)janken + side * sizeof(CoinSet));
                for (i = 0, x = COIN_X(0); i < HANDS; i++) {
                    ADD_COIN(waitingSet->coins[0].coin.sprites[coin], 0, x, COIN_Y, 1);
                    NEXT_COIN(coin)
                    ADD_CURSOR(waitingSet->coins[0].cursor.sprites[cursor], handX);
                    x += COIN_X(1) - COIN_X(0);
                }
                return;
            } else {
                switch (janken->phase) {
                case 0: {
                    /* The chosen coin goes to the middle, the others leave. */
                    int x, engine, coin, hand;

                    if (side == SIDE_PLAYER) {
                        hand = janken->hand;
                        engine = ENGINE_SUB;
                        coin = COIN_HAND;
                    } else {
                        hand = janken->opponentHand;
                        engine = ENGINE_MAIN;
                        coin = COIN_BACK;
                    }
                    way = COIN_MIDDLE_X - COIN_X(hand);
                    for (i = 0, x = COIN_X(0); i < HANDS; i++) {
                        if (i == hand) {
                            ADD_COIN(set->coins[0].coin.sprites[coin], 0,
                                COIN_MIDDLE_X - way * (16 - janken->timer % 16) / 16, COIN_Y, 1);
                        } else {
                            int y;

                            if (side != SIDE_PLAYER) {
                                y = COIN_Y - (janken->timer % 16) * 12;
                            } else {
                                y = (janken->timer % 16) * 4 + COIN_Y;
                            }
                            ADD_COIN(set->coins[0].coin.sprites[coin], 0, x, y, 1);
                        }
                        NEXT_COIN(coin)
                        x += COIN_X(1) - COIN_X(0);
                    }
                    break;
                }
                case 1: {
                    /* The player's coin goes up to the opponent's. */
                    int engine, coin, y;

                    if (side == SIDE_PLAYER) {
                        engine = ENGINE_SUB;
                        coin = janken->hand + COIN_HAND;
                    } else {
                        engine = ENGINE_MAIN;
                        coin = COIN_BACK;
                    }
                    if (side != SIDE_PLAYER) {
                        y = COIN_Y;
                    } else {
                        y = (16 - janken->timer % 16) * COIN_WAY / 16 + COIN_EDGE_Y;
                    }
                    ADD_COIN(set->coins[0].coin.sprites[coin], 0, COIN_MIDDLE_X, y, 1);
                    break;
                }
                }
            }
        }
        break;
    }
    case STEP_TURN_COIN: {
        int side;
        Janken *set = janken;
        int engine, coin, frame, y;

        for (side = 0; side < SIDES; set = NEXT_SET(set), side++) {
            if (side == SIDE_PLAYER) {
                engine = ENGINE_SUB;
                coin = data->playerHand + COIN_HAND;
                /* 28 off here and on again below: it only matches so, as in three cases below. */
                y = COIN_EDGE_Y - 28;
                frame = 0;
            } else {
                engine = ENGINE_MAIN;
                coin = data->opponentHand + COIN_TURN_TO_HAND;
                y = COIN_Y - 28;
                frame = -1;
                if (Link_GetKind() != LINK_NONE && data->handReceived == 0) {
                    coin = COIN_BACK;
                    frame = 0;
                }
            }
            y += 28;
            ADD_COIN(set->coins[0].coin.sprites[coin], frame, COIN_MIDDLE_X, y, 1);
        }
        break;
    }
    case STEP_RESULT: {
        /* A light passes over the winner's coin, and the other one leaves. */
        if (data->result != 0) {
            if (data->result > 0) {
                cursor3 = SIDE_PLAYER;
                engine = ENGINE_SUB;
                hand3 = COIN_EDGE_Y - 28;
            } else if (data->result < 0) {
                engine = ENGINE_MAIN;
                cursor3 = SIDE_OPPONENT;
                hand3 = COIN_Y - 28;
            }
            if (CellAnimation_IsPlaying(janken->coins[cursor3].shine.sprites[0]) != 0) {
                Ov003_AddSprite(janken, engine, janken->coins[cursor3].shine.sprites[0], -1,
                    COIN_MIDDLE_X, hand3 + 28, 0, 0, SHINE_PICTURE, SHINE_COLOURS);
            }
        }
        {
            int i, coin, engine, y;

            for (i = 0; i < SIDES; i++) {
                if (i == SIDE_PLAYER) {
                    engine = ENGINE_SUB;
                    y = COIN_EDGE_Y;
                    if (data->result == -1) {
                        y = janken->timer * 6 / 8 + COIN_EDGE_Y;
                    }
                    coin = data->playerHand + COIN_HAND;
                } else {
                    engine = ENGINE_MAIN;
                    y = COIN_Y;
                    if (data->result == 1) {
                        y = COIN_Y - janken->timer * 6 / 8;
                    }
                    coin = data->opponentHand + COIN_HAND;
                }
                ADD_COIN(janken->coins[i].coin.sprites[coin], 0, COIN_MIDDLE_X, y, 1);
            }
        }
        break;
    }
    case STEP_DRAW: {
        int side, i;
        Janken *set = janken;

        for (side = 0; side < SIDES; side++, set = NEXT_SET(set)) {
            switch (janken->phase) {
            case 0: {
                /* The opponent's coin turns over again. */
                int engine, coin, y, frame;

                if (side == SIDE_PLAYER) {
                    engine = ENGINE_SUB;
                    coin = data->playerHand + COIN_HAND;
                    y = COIN_EDGE_Y - 28;
                    frame = 0;
                } else {
                    y = COIN_Y - 28;
                    frame = -1;
                    coin = data->opponentHand + COIN_TURN_BACK;
                    engine = ENGINE_MAIN;
                }
                ADD_COIN(set->coins[0].coin.sprites[coin], frame, COIN_MIDDLE_X, y + 28, 1);
                break;
            }
            case 1: {
                /* The way back of STEP_COIN_TO_EDGE, here and in the next phase. */
                int engine, coin, y;

                if (side == SIDE_PLAYER) {
                    engine = ENGINE_SUB;
                    coin = janken->hand + COIN_HAND;
                    y = (janken->timer % 16) * COIN_WAY / 16 + COIN_EDGE_Y;
                } else {
                    engine = ENGINE_MAIN;
                    coin = COIN_BACK;
                    y = COIN_Y;
                }
                ADD_COIN(set->coins[0].coin.sprites[coin], 0, COIN_MIDDLE_X, y, 1);
                break;
            }
            case 2: {
                int x, engine, coin, hand;

                if (side == SIDE_PLAYER) {
                    hand = janken->hand;
                    engine = ENGINE_SUB;
                    coin = COIN_HAND;
                } else {
                    hand = janken->opponentHand;
                    engine = ENGINE_MAIN;
                    coin = COIN_BACK;
                }
                way8 = COIN_MIDDLE_X - COIN_X(hand);
                for (i = 0, x = COIN_X(0); i < HANDS; i++) {
                    if (i == hand) {
                        ADD_COIN(set->coins[0].coin.sprites[coin], 0,
                            COIN_MIDDLE_X - way8 * (janken->timer % 16) / 16, COIN_Y, 1);
                    } else {
                        int y;

                        if (side != SIDE_PLAYER) {
                            y = COIN_Y - (16 - janken->timer % 16) * 12;
                        } else {
                            y = (16 - janken->timer % 16) * 4 + COIN_Y;
                        }
                        ADD_COIN(set->coins[0].coin.sprites[coin], 0, x, y, 1);
                    }
                    NEXT_COIN(coin)
                    x += COIN_X(1) - COIN_X(0);
                }
                break;
            }
            }
        }
        break;
    }
    case STEP_COIN_OUT: {
        int coin, engine, y, side;

        if (data->result == 1) {
            side = SIDE_PLAYER;
            engine = ENGINE_SUB;
            coin = data->playerHand + COIN_HAND;
            y = COIN_EDGE_Y - 28;
        } else {
            side = SIDE_OPPONENT;
            engine = ENGINE_MAIN;
            coin = data->opponentHand + COIN_HAND;
            y = COIN_Y - 28;
        }
        ADD_COIN(janken->coins[side].coin.sprites[coin], 0,
            COIN_OUT_X - (16 - janken->timer) * (COIN_OUT_X - COIN_MIDDLE_X) / 16, y + 28, 1);
        break;
    }
    }
}
