/* func_020614d8: bounds-checked 1-byte append to a growable buffer.
 * Asserts if count has already reached capacity. */

extern void Assert_Fail(const char *expr, const char *file, const char *func, int line);
extern char data_021014c0[];
extern char data_02101448[];

typedef struct {
    char *buf;   /* +0x0 */
    int   cap;   /* +0x4 */
    int   count; /* +0x8 */
} Obj020614d8;

void func_020614d8(Obj020614d8 *self, int val) {
    if (self->count >= self->cap) {
        Assert_Fail(data_021014c0, data_02101448, 0, 0x23);
    }
    self->buf[self->count++] = (char)val;
}
