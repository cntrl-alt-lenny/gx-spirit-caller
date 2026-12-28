#include "../game/ov002_turn.h"

/* Interior label for the request and reply arrays. */
extern struct {
    char pad0[0xa0];
    u16 values[8];
    u16 reply[8];
} gOv002_DuelRequestAndReply;
#define REQUEST gOv002_DuelRequestAndReply

u16 Ov002_GetSecondReplyValue(void) {
    return REQUEST.reply[1];
}
