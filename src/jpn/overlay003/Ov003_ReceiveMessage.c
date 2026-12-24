#include "../game/ov003_core.h"

/* Takes the next message of the other console. The order is that of the sender. */
int Ov003_ReceiveMessage(void) {
    u16 message[16];

    if (Link_GetKind() == LINK_NONE) {
        return 1;
    }
    if (Link_IsConnected() == 0) {
        return 0;
    }
    {
        JankenData *data = &gOv003_SceneState;

        if (Link_Receive(MESSAGE_CHANNEL, message) == 0) {
            return 1;
        }
        switch (message[0]) {
        case MESSAGE_HAND:
            data->handReceived = 1;
            data->opponentHand = message[1];
            break;
        case MESSAGE_ORDER_CURSOR:
            data->order = message[1] ^ 1;
            break;
        case MESSAGE_ORDER:
            data->orderReceived = 1;
            data->order = message[1] ^ 1;
            break;
        case MESSAGE_DONE:
            data->opponentDone = 1;
            break;
        }
        return 1;
    }
}
