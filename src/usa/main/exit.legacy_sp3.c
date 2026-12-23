typedef void (*fn_020a6b54_t)(void);
typedef struct {
    int             _f0;
    fn_020a6b54_t   fn;          /* +0x4 */
    int             _f8;
    int             flag;        /* +0xc */
} ctx_020a6b54_t;

extern ctx_020a6b54_t data_021a9e50;
extern void __destroy_global_chain(void);
extern void __exit(void *p);

void exit(void *arg) {
    if (data_021a9e50.flag == 0) {
        __destroy_global_chain();
        if (data_021a9e50.fn != 0) {
            data_021a9e50.fn();
            data_021a9e50.fn = 0;
        }
    }
    __exit(arg);
}
