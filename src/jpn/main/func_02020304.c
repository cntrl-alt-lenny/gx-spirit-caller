/* Tags 0 and 15 report success and failure to the callback. Other tags set an error. */

typedef void (*fn_02020358_t)(int x);

typedef struct {
    char            _pad0[0x2];
    unsigned short  tag;         /* +0x2 */
    char            _pad1[0x1c];
    fn_02020358_t   fn;          /* +0x20 */
} ctx_02020358_t;

extern void Wh_SetError(unsigned int tag);

void Wh_OnDataSent(ctx_02020358_t *ctx) {
    unsigned short t = ctx->tag;
    if (t != 0 && t != 0xf) {
        Wh_SetError(t);
        return;
    }
    if (ctx->fn == 0) return;
    ctx->fn(t == 0 ? 1 : 0);
}
