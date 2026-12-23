/* func_020343e0: side-effect call + global zero. Calls
 * func_02034134() (return discarded) then sets data_0219b1fc = 0.
 */

extern int func_02034134(void);
extern void *data_0219b1fc;

void func_020343e0(void) {
    func_02034134();
    data_0219b1fc = 0;
}
