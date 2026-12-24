#include "../game/ov003_core.h"

#define ADD_BAR(sprite, x, y) \
    Ov003_AddSprite(janken, engine, sprite, 0, x, y, 1, 1, ORDER_BAR_PICTURE, ORDER_BAR_COLOURS)
#define ADD_CURSOR(sprite, frame, y) \
    Ov003_AddSprite(janken, engine, sprite, frame, ORDER_CHOSEN_X - 1, y, 0, 1, \
        ORDER_CURSOR_PICTURE, ORDER_CURSOR_COLOURS)

/* Palettes of the texts: white, or yellow on the chosen bar. */
enum { PALETTE_ORDER = 10, PALETTE_ORDER_CHOSEN };

#define OUT_X 256
#define SLIDE_X(timer) (OUT_X - (timer) * (OUT_X - ORDER_CHOSEN_X) / 16)

/* The rows "first" and "second" on the screen of the winner. In the end each side has one bar with
 * what it is. JankenData.order is that of the player, so the opponent's row is the other one. */
void Ov003_AddOrderBars(Janken *janken) {
    int cursor, chosenCursor, chosen;
    JankenData *data = &gOv003_SceneState;

    switch (janken->step) {
    case STEP_ORDER_IN: {
        int engine, side, bar, i;

        if (data->result < 0) {
            engine = ENGINE_MAIN;
            side = SIDE_OPPONENT;
            bar = ORDER_BAR_RED;
        } else {
            side = SIDE_PLAYER;
            bar = ORDER_BAR_BLUE;
            cursor = 0;
            engine = ENGINE_SUB;
        }
        for (i = 0; i < ORDERS; i++) {
            ADD_BAR(janken->orders[side].bar.sprites[bar], SLIDE_X(janken->timer),
                ORDER_ROW_Y(i));
            Ov003_AddOrderText(janken, side, i, PALETTE_ORDER, SLIDE_X(janken->timer));
        }
        break;
    }
    case STEP_CHOOSE_ORDER: {
        int side, engine, i, isChosen, y, x, bar;

        if (data->result < 0) {
            engine = ENGINE_MAIN;
            bar = ORDER_BAR_RED;
            side = SIDE_OPPONENT;
            cursor = ORDER_BAR_RED;
            chosen = 1 - data->order;
        } else {
            side = SIDE_PLAYER;
            chosen = data->order;
            bar = ORDER_BAR_BLUE;
            cursor = ORDER_BAR_BLUE;
            engine = ENGINE_SUB;
        }
        for (i = 0, y = ORDER_ROW_Y(0); i < ORDERS; i++) {
            isChosen = chosen == i;
            x = ORDER_BAR_X - (isChosen << 4);
            ADD_BAR(janken->orders[side].bar.sprites[bar + isChosen], x, y);
            Ov003_AddOrderText(janken, side, i, isChosen ? PALETTE_ORDER_CHOSEN : PALETTE_ORDER,
                x);
            y += ORDER_ROW_HEIGHT;
        }
        ADD_CURSOR(janken->orders[side].cursor.sprites[cursor], -1, ORDER_ROW_Y(chosen) - 1);
        break;
    }
    case STEP_ORDER_CHOSEN:
        switch (janken->phase) {
        case 0: {
            /* The other row leaves. */
            int i, y, engine, side, bar, isChosen;

            if (data->result < 0) {
                chosen = 1 - data->order;
                engine = ENGINE_MAIN;
                side = SIDE_OPPONENT;
                bar = ORDER_BAR_RED;
                chosenCursor = ORDER_BAR_RED + 1;
            } else {
                side = SIDE_PLAYER;
                chosen = data->order;
                bar = ORDER_BAR_BLUE;
                engine = ENGINE_SUB;
                chosenCursor = ORDER_BAR_BLUE + 1;
            }
            for (i = 0, y = ORDER_ROW_Y(0); i < ORDERS; i++) {
                isChosen = chosen == i;
                ADD_BAR(janken->orders[side].bar.sprites[bar + isChosen],
                    isChosen ? ORDER_CHOSEN_X : ORDER_BAR_X + janken->timer * 8, y);
                Ov003_AddOrderText(janken, side, i,
                    isChosen ? PALETTE_ORDER_CHOSEN : PALETTE_ORDER,
                    isChosen ? ORDER_CHOSEN_X : ORDER_BAR_X + janken->timer * 8);
                y += ORDER_ROW_HEIGHT;
            }
            ADD_CURSOR(janken->orders[side].cursor.sprites[chosenCursor], -1,
                ORDER_ROW_Y(chosen) - 1);
            break;
        }
        case 1: {
            /* It comes in on the screen of the other side. */
            int y, engine, side, bar, chosen;

            if (data->result < 0) {
                chosen = 1 - data->order;
                side = SIDE_OPPONENT;
                engine = ENGINE_MAIN;
                bar = ORDER_BAR_RED + 1;
            } else {
                chosen = data->order;
                side = SIDE_PLAYER;
                engine = ENGINE_SUB;
                bar = ORDER_BAR_BLUE + 1;
            }
            y = chosen * ORDER_ROW_HEIGHT;
            ADD_BAR(janken->orders[side].bar.sprites[bar], ORDER_CHOSEN_X, y + ORDER_ROW_Y(0));
            Ov003_AddOrderText(janken, side, chosen, PALETTE_ORDER_CHOSEN, ORDER_CHOSEN_X);
            ADD_CURSOR(janken->orders[side].cursor.sprites[bar], 0, y + ORDER_ROW_Y(0) - 1);
            side = 1 - side;
            engine = engine == ENGINE_MAIN ? ENGINE_SUB : ENGINE_MAIN;
            bar = bar == ORDER_BAR_RED + 1 ? ORDER_BAR_BLUE + 1 : ORDER_BAR_RED + 1;
            chosen = 1 - chosen;
            ADD_BAR(janken->orders[side].bar.sprites[bar], SLIDE_X(janken->timer % 16),
                ORDER_ROW_Y(chosen));
            Ov003_AddOrderText(janken, side, chosen, PALETTE_ORDER_CHOSEN,
                SLIDE_X(janken->timer % 16));
            break;
        }
        }
        break;
    case STEP_WAIT:
    case STEP_FLASH:
    case STEP_END: {
        int engine, side, bar, chosen;

        if (data->result < 0) {
            chosen = 1 - data->order;
            side = SIDE_OPPONENT;
            engine = ENGINE_MAIN;
            bar = ORDER_BAR_RED + 1;
        } else {
            chosen = data->order;
            side = SIDE_PLAYER;
            engine = ENGINE_SUB;
            bar = ORDER_BAR_BLUE + 1;
        }
        ADD_BAR(janken->orders[side].bar.sprites[bar], ORDER_CHOSEN_X, ORDER_ROW_Y(chosen));
        Ov003_AddOrderText(janken, side, chosen, PALETTE_ORDER_CHOSEN, ORDER_CHOSEN_X);
        engine = engine == ENGINE_MAIN ? ENGINE_SUB : ENGINE_MAIN;
        side = 1 - side;
        bar = bar == ORDER_BAR_RED + 1 ? ORDER_BAR_BLUE + 1 : ORDER_BAR_RED + 1;
        chosen = 1 - chosen;
        ADD_BAR(janken->orders[side].bar.sprites[bar], ORDER_CHOSEN_X, ORDER_ROW_Y(chosen));
        Ov003_AddOrderText(janken, side, chosen, PALETTE_ORDER_CHOSEN, ORDER_CHOSEN_X);
        break;
    }
    }
}
