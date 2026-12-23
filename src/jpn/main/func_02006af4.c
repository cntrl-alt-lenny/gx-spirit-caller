/* func_02006af4: init a 0x48 stack record, run it against arg, return the
 * result and (if nonzero) finalize.
 *   func_02098294(&buf)
 *   r = func_02097f44(&buf, arg)
 *   if (r) func_02097efc(&buf)
 *   return r
 */

extern void func_02098294(void *p);
extern int  func_02097f44(void *p, void *arg);
extern void func_02097efc(void *p);

int func_02006af4(void *arg) {
    char buf[0x48];
    int r;
    func_02098294(buf);
    r = func_02097f44(buf, arg);
    if (r != 0) {
        func_02097efc(buf);
    }
    return r;
}
