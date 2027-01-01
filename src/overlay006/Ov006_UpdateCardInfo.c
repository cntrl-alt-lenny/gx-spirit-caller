#include "game/ov006_core.h"

int Ov006_UpdateCardInfo(CardInfo *info) {
    if (info->isShown) {
        int signals;

        if (info->viewChanged) {
            int part;

            if (info->isUnknown) {
                part = 1;
            } else if (info->isSecondView) {
                part = 2;
            } else {
                part = 0;
            }
            CardText_SetView(part);
            info->viewChanged = 0;
        }
        CardText_SetCard(info->card);
        if (CardText_HasMore()) {
            if (gKeys.pressed & KEY_Y) {
                CardText_TurnPage();
            }
        }
        CardText_Update();
        signals = Script_GetSharedValue(SHARED_FLAGS);
        if (info->isSecondView) {
            signals |= SIGNAL_SECOND_VIEW;
        } else {
            signals &= ~SIGNAL_SECOND_VIEW;
        }
        Script_SetSharedValue(SHARED_FLAGS, signals);
    }
    return 0;
}
