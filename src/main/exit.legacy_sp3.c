typedef void (*fn_020a6b54_t)(void);
typedef struct {
    int             _f0;
    fn_020a6b54_t   fn;          /* +0x4 */
    int             _f8;
    int             flag;        /* +0xc */
} ctx_020a6b54_t;

extern ctx_020a6b54_t gExitState;
extern void __destroy_global_chain(void);
extern void __exit(int p);

void exit(int arg) {
    if (gExitState.flag == 0) {
        __destroy_global_chain();
        if (gExitState.fn != 0) {
            gExitState.fn();
            gExitState.fn = 0;
        }
    }
    __exit(arg);
}
