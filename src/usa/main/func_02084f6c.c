/* func_02084f6c: claim the data_021a4740 slot if currently null —
 * zero out the arg's first int and then save the arg pointer.
 *
 * If the global slot is null on entry, *arg = 0 then global = arg.
 * If non-null, fall through with no side effect.
 */

extern int *data_021a4740;

void func_02084f6c(int *p) {
    if (data_021a4740 == 0) {
        *p = 0;
        data_021a4740 = p;
    }
}
