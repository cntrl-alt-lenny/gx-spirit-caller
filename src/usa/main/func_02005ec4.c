/* func_02005ec4: init a struct, run two calls, then branch on a probe.
 *   func_02094410(0, data_02103c94, 0x2c)
 *   func_0209a3b0()
 *   if (func_0209a304(&buf)) func_0209a1bc(&buf); else func_02093b08();
 * stack is sub sp,#8 -> one 8-byte scratch buffer passed by address.
 */

extern char data_02103c94[];
extern void func_02094410(int a, void *b, int c);
extern void func_0209a3b0(void);
extern int  func_0209a304(void *p);
extern void func_0209a1bc(void *p);
extern void func_02093b08(void);

void func_02005ec4(void) {
    char buf[8];
    func_02094410(0, data_02103c94, 0x2c);
    func_0209a3b0();
    if (func_0209a304(buf) != 0) {
        func_0209a1bc(buf);
    } else {
        func_02093b08();
    }
}
