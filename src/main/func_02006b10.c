/* func_02006b10: init a 0x48 stack record, run it against arg, return the
 * result and (if nonzero) finalize.
 *   func_02098388(&buf)
 *   r = func_02098038(&buf, arg)
 *   if (r) func_02097ff0(&buf)
 *   return r
 */

extern void func_02098388(void *p);
extern int  func_02098038(void *p, void *arg);
extern void func_02097ff0(void *p);

int func_02006b10(void *arg) {
    char buf[0x48];
    int r;
    func_02098388(buf);
    r = func_02098038(buf, arg);
    if (r != 0) {
        func_02097ff0(buf);
    }
    return r;
}
