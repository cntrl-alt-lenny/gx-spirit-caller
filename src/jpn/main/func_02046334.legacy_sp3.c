typedef void (*fn_020463dc_t)(void *a, void *b, int c);
typedef struct {
    char            _pad0[0x28];
    int             state;       /* +0x28 */
    char            _pad1[0x4c]; /* 0x2c..0x77 */
    fn_020463dc_t   fn;          /* +0x78 */
    int             arg2;        /* +0x7c */
} ctx_020463dc_t;

extern ctx_020463dc_t *data_0219da0c;
extern void func_0204664c(void);

void func_02046334(void *arg0, void *arg1) {
    if (data_0219da0c->state != 4) func_0204664c();
    data_0219da0c->fn(arg0, arg1, data_0219da0c->arg2);
}
