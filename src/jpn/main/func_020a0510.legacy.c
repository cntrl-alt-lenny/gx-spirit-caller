/* func_020a0510: forward to func_020a0288(a0, a1, 0xffff, 2, 1) (5th arg on the
 * stack). Legacy 1.2/sp2p3. */
extern int func_020a0288(void *, int, int, int, int);
int func_020a0510(void *a0, int a1){
    return func_020a0288(a0, a1, 0xffff, 2, 1);
}
