/* func_0201a0dc: test bit (ret-68) of the +0xa74 mask word in the shared mode global. `field & (1 <<
 * n)` swaps the alloc.
 */
extern char data_02104e6c[];
extern int func_020191dc(int);

int func_0201a0dc(int arg0) {
    int n = func_020191dc(arg0) - 68;
    return (1 << n) & *(int *)(data_02104e6c + 0xa74);
}
