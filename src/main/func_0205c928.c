/* func_0205c928: straight-line sequence of toggle calls on arg0.
 *   func_02055204(p, 0x4000); ...0x8000;0x10000;0x20000;0x40000
 *   func_020551b8(p, 0x4000); ...0x8000;0x10000
 *   func_02055170(p); func_02055128(p)
 */

extern int func_02055128(void *sock);
extern int func_02055170(void *sock);
extern int func_020551b8(void *sock, int size);
extern int func_02055204(void *sock, int size);

void func_0205c928(void *p) {
    func_02055204(p, 0x4000);
    func_02055204(p, 0x8000);
    func_02055204(p, 0x10000);
    func_02055204(p, 0x20000);
    func_02055204(p, 0x40000);
    func_020551b8(p, 0x4000);
    func_020551b8(p, 0x8000);
    func_020551b8(p, 0x10000);
    func_02055170(p);
    func_02055128(p);
}
