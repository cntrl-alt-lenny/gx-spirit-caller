/* func_02032988: dispatch-or-default-1 (sp1p5 default). */

typedef int (*fn_020329dc_t)(void *arg);

typedef struct {
    char            _pad[0xed0];
    fn_020329dc_t   fn;          /* +0xed0 */
} ctx_020329dc_t;

int func_02032988(void *arg, ctx_020329dc_t *ctx) {
    fn_020329dc_t fn = ctx->fn;
    int result = 1;
    if (fn != 0) result = fn(arg);
    return result;
}
