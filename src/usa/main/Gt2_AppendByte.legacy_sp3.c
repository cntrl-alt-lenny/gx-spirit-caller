#include "../game/gt2_data.h"
#include "../game/datagrams.h"
#include "../game/buddy_service.h"

void Gt2_AppendByte(Gt2Buffer *self, int val) {
    if (self->len >= self->size) {
        Assert_Fail(gGt2BufferLengthAssertText, gGt2BufferFileName, 0, 0x23);
    }
    self->data[self->len++] = (char)val;
}
