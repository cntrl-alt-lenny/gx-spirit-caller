/* func_02041420: optional dispatch through deep-struct field + cleanup call.
 * Pool entry holds a single global arg passed to the callback.
 */

typedef void (*fn_02041470_t)(void *a, int v, int z);
typedef struct {
    char            _pad[0x1014];
    fn_02041470_t   fn;          /* +0x1014 */
} ctx_02041470_t;

extern void *data_020fe7e0;
extern void func_02094500(void *p, int b, int c);

void func_02041420(ctx_02041470_t *ctx, int *p) {
    int v = *p;
    fn_02041470_t fn = ctx->fn;
    if (v != 0) {
        fn(&data_020fe7e0, v, 0);
    }
    func_02094500(p, 0, 0x10);
}
