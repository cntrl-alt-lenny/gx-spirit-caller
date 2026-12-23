/* func_020a0604: forward to func_020a037c(a0, a1, 0xffff, 2, 1) (5th arg on the
 * stack). Legacy 1.2/sp2p3. */
extern int func_020a037c(void *, int, int, int, int);
int func_020a0604(void *a0, int a1){
    return func_020a037c(a0, a1, 0xffff, 2, 1);
}
