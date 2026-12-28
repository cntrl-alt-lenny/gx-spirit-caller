/* Gt2_AppendByte: bounds-checked 1-byte append to a growable buffer.
 * Asserts if count has already reached capacity. */

extern void Assert_Fail(const char *expr, const char *file, const char *func, int line);
extern char gGt2BufferLengthAssertText[];
extern char gGt2BufferFileName[];

typedef struct {
    char *buf;   /* +0x0 */
    int   cap;   /* +0x4 */
    int   count; /* +0x8 */
} Obj020614d8;

void Gt2_AppendByte(Obj020614d8 *self, int val) {
    if (self->count >= self->cap) {
        Assert_Fail(gGt2BufferLengthAssertText, gGt2BufferFileName, 0, 0x23);
    }
    self->buf[self->count++] = (char)val;
}
