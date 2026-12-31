/* Letting go of a coin on the touch screen asks for SOUND_DECIDE here, and Ov003_PlayJanken asks for
 * it again. In the European version only Ov003_PlayJanken does. */
#include "../game/ov003_core.h"

#define WIFI_TIME (10 * 60)         /* frames */

/* The keys or the touch screen choose one of the three coins. Returns 1 when that is done. */
int Ov003_ChooseHand(Janken *janken) {
    JankenData *data = &gOv003_SceneState;
    int i;

    /* Without a player the hand only depends on which console this is. */
    if (gDuelPlayerControls[gSharedState.player] == CONTROL_COMPUTER) {
        data->playerHand = !Link_IsHost();
        janken->hand = data->playerHand;
        return 1;
    }
    if (Link_GetKind() == LINK_WIFI) {
        janken->timer++;
        if (janken->timer >= WIFI_TIME) {
            data->playerHand = janken->hand;
            return 1;
        }
    }
    if (gKeys.held) {
        if (gKeys.repeated & KEY_RIGHT) {
            janken->hand++;
            if (janken->hand > HANDS - 1) {
                janken->hand = 0;
            }
            PLAY_SOUND(SOUND_CURSOR);
        } else if (gKeys.repeated & KEY_LEFT) {
            janken->hand--;
            if (janken->hand < 0) {
                janken->hand = HANDS - 1;
            }
            PLAY_SOUND(SOUND_CURSOR);
        } else if (gKeys.pressed & KEY_A) {
            data->playerHand = janken->hand;
            return 1;
        }
    } else if (Touch_IsHeldRaw()) {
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
                PLAY_SOUND(SOUND_DECIDE);
                return 1;
            }
        }
    }
    return 0;
}

