#include "game/ov003_core.h"

#define WIFI_TIME (10 * 60)         /* frames */

/* The keys or the touch screen choose one of the three coins. Returns 1 when that is done. */
int Ov003_ChooseHand(Janken *janken) {
    JankenData *data = &gOv003_SceneState;
    int i;

    /* Without a player the hand only depends on which console this is. */
    if (data_02104cec[data_021040ac.player] == CONTROL_COMPUTER) {
        data->playerHand = !func_02034844();
        janken->hand = data->playerHand;
        return 1;
    }
    if (func_02034784() == LINK_WIFI) {
        janken->timer++;
        if (janken->timer >= WIFI_TIME) {
            data->playerHand = janken->hand;
            return 1;
        }
    }
    if (data_02104bac.held) {
        if (data_02104bac.repeated & KEY_RIGHT) {
            janken->hand++;
            if (janken->hand > HANDS - 1) {
                janken->hand = 0;
            }
            PLAY_SOUND(SOUND_CURSOR);
        } else if (data_02104bac.repeated & KEY_LEFT) {
            janken->hand--;
            if (janken->hand < 0) {
                janken->hand = HANDS - 1;
            }
            PLAY_SOUND(SOUND_CURSOR);
        } else if (data_02104bac.pressed & KEY_A) {
            data->playerHand = janken->hand;
            return 1;
        }
    } else if (func_020061ac()) {
        for (i = 0; i < HANDS; i++) {
            if (Ov003_IsTouchInRect(janken, &gOv003_Buttons.list[i]) && janken->hand != i) {
                janken->hand = i;
                PLAY_SOUND(SOUND_CURSOR);
                return 0;
            }
        }
        return 0;
    } else {
        int j;
        JankenButton *button;

        for (j = 0, button = gOv003_Buttons.list; j < HANDS; j++, button++) {
            if (Ov003_IsReleaseInRect(janken, button)) {
                data->playerHand = janken->hand;
                return 1;
            }
        }
    }
    return 0;
}
