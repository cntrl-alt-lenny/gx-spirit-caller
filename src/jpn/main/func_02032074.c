/* func_02032074: conditional cleanup + global clear (sp1p5 default). */

typedef void (*fn_020320c8_t)(void *p);

typedef struct {
    char            _pad[0x14];
    fn_020320c8_t   fn;          /* +0x14 */
} ctx_020320c8_t;

extern void *data_0219b1d0;
extern void func_02031eec(ctx_020320c8_t *list);

void func_02032074(ctx_020320c8_t *p) {
    if (p != 0) {
        fn_020320c8_t fn = p->fn;
        func_02031eec(p);
        fn(p);
    }
    data_0219b1d0 = 0;
}
