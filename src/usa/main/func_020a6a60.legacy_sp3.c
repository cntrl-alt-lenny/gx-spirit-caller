typedef void (*fn_020a6b54_t)(void);
typedef struct {
    int             _f0;
    fn_020a6b54_t   fn;          /* +0x4 */
    int             _f8;
    int             flag;        /* +0xc */
} ctx_020a6b54_t;

extern ctx_020a6b54_t data_021a9e50;
extern void func_020b41bc(void);
extern void func_020a6aac(void *p);

void func_020a6a60(void *arg) {
    if (data_021a9e50.flag == 0) {
        func_020b41bc();
        if (data_021a9e50.fn != 0) {
            data_021a9e50.fn();
            data_021a9e50.fn = 0;
        }
    }
    func_020a6aac(arg);
}
