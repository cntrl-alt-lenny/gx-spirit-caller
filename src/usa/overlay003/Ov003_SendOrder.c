#include "../game/ov003_core.h"

/* Tells the other console where the cursor is or, at the end, what the choice is. */
int Ov003_SendOrder(Janken *janken, int order, int isFinal) {
    if (isFinal == 0) {
        if (func_02034734() != LINK_NONE) {
            u16 message[2];

            message[0] = MESSAGE_ORDER_CURSOR;
            message[1] = order;
            func_02034838(MESSAGE_CHANNEL, message, sizeof(message));
        }
    } else {
        if (func_02034734() != LINK_NONE) {
            u16 message[2];

            message[0] = MESSAGE_ORDER;
            message[1] = order;
            func_02034838(MESSAGE_CHANNEL, message, sizeof(message));
        }
    }
    return 1;
}
