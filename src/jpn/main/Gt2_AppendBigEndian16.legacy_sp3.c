/* Gt2_AppendBigEndian16: bounds-checked 2-byte big-endian append to a growable
 * buffer. Asserts if writing 2 more bytes would exceed capacity. */

extern void Assert_Fail(const char *expr, const char *file, const char *func, int line);
extern char gGt2BufferShortSpaceAssertText[];
extern char gGt2BufferFileName[];

typedef struct {
    char *buf;   /* +0x0 */
    int   cap;   /* +0x4 */
    int   count; /* +0x8 */
} Obj02061464;

void Gt2_AppendBigEndian16(Obj02061464 *self, int val) {
    if (self->count + 2 > self->cap) {
        Assert_Fail(gGt2BufferShortSpaceAssertText, gGt2BufferFileName, 0, 0x2e);
    }
    self->buf[self->count++] = (char)(val >> 8);
    self->buf[self->count++] = (char)val;
}
