/* func_02074638: clear flag + optional dispatch + clear pointer (sp2p3). */

typedef void (*fn_02074720_t)(void *q);

typedef struct {
    char            _pad0[0x455];
    unsigned char   flag;        /* +0x455 */
    char            _pad1[0x3ce];
    void           *q;           /* +0x824 */
} inner_02074720_t;

typedef struct {
    char                _pad[0xc];
    inner_02074720_t   *p;       /* +0xc */
} arg_02074720_t;

extern fn_02074720_t data_0219ee2c;

void func_02074638(arg_02074720_t *arg) {
    inner_02074720_t *p = arg->p;
    p->flag = 0;
    if (p->q != 0) {
        data_0219ee2c(p->q);
    }
    p->q = 0;
}
