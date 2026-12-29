/* Gt2_AppendBigEndian16: bounds-checked 2-byte big-endian append to a growable
 * buffer. Asserts if writing 2 more bytes would exceed capacity. */

#include "../game/gt2_data.h"
#include "../game/datagrams.h"
#include "../game/buddy_service.h"

void Gt2_AppendBigEndian16(Gt2Buffer *self, int val) {
    if (self->len + 2 > self->size) {
        Assert_Fail(gGt2BufferShortSpaceAssertText, gGt2BufferFileName, 0, 0x2e);
    }
    self->data[self->len++] = (char)(val >> 8);
    self->data[self->len++] = (char)val;
}
