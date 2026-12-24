#include "../game/ov003_core.h"

#define WIFI_TIME (10 * 60)         /* frames */

/* The winner says who goes first. Returns 1 when that is done. */
int Ov003_ChooseOrder(Janken *janken) {
    JankenData *data = &gOv003_SceneState;
    int old, i;

    switch (data_02104c0c[data_02103fcc.player ^ (data->result < 0)]) {
    case CONTROL_COMPUTER:
        /* It goes up and down for a while, and takes the first turn three times out of four. */
        old = data->order;
        janken->timer++;
        if (janken->timer < 32) {
            data->order = (janken->timer / 8) & 1;
        } else {
            data->order = (func_020a9828() % 4) > 0;
        }
        if (data->order != old) {
            Ov003_SendOrder(janken, data->order, 0);
        }
        if (janken->timer >= 32) {
            PLAY_SOUND(SOUND_DECIDE);
        }
        return janken->timer >= 32;
    case CONTROL_REMOTE:
        if (data->orderReceived) {
            PLAY_SOUND(SOUND_DECIDE);
        }
        return data->orderReceived;
    default:
        if (func_02034734() == LINK_WIFI) {
            janken->timer++;
            if (janken->timer >= WIFI_TIME) {
                PLAY_SOUND(SOUND_DECIDE);
                return 1;
            }
        }
        if (data_02104acc.held) {
            if (data_02104acc.repeated & (KEY_UP | KEY_DOWN)) {
                data->order = 1 - data->order;
                Ov003_SendOrder(janken, data->order, 0);
                PLAY_SOUND(SOUND_CURSOR);
            } else if (data_02104acc.pressed & KEY_A) {
                PLAY_SOUND(SOUND_DECIDE);
                return 1;
            }
        } else if (func_02006190()) {
            for (i = 0; i < ORDERS; i++) {
                if (Ov003_IsTouchInRect(janken, &gOv003_Buttons.list[i + HANDS]) &&
                    data->order != i) {
                    data->order = i;
                    Ov003_SendOrder(janken, i, 0);
                    PLAY_SOUND(SOUND_CURSOR);
                    return 0;
                }
            }
            return 0;
        } else {
            for (i = 0; i < ORDERS; i++) {
                if (Ov003_IsReleaseInRect(janken, &gOv003_Buttons.list[i + HANDS])) {
                    PLAY_SOUND(SOUND_DECIDE);
                    return 1;
                }
            }
        }
    }
    return 0;
}
