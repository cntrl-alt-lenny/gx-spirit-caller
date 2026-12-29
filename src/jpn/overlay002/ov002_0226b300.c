#include "../game/ov002_turn.h"
#include "../game/ov002_request.h"

u16 Ov002_GetSecondReplyValue(void) {
    return REQUEST.reply[1];
}
