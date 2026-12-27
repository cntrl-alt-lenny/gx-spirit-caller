#include "../game/ov002_turn.h"

/* Interior label for the request and reply arrays. */
extern struct {
    char pad0[0xa0];
    u16 values[8];
    u16 reply[8];
} data_ov002_022d0d8c;
#define REQUEST data_ov002_022d0d8c

u16 Ov002_GetSecondReplyValue(void) {
    return REQUEST.reply[1];
}
