/* func_ov011_021c9e8c: indirect tail-call, sibling of
 * func_ov011_021c9e80 pointing at func_ov000_021b18c8 instead.
 *
 *     ldr ip, =func_ov000_021b18c8
 *     bx  ip
 */

extern char func_ov000_021b18c8[];

void func_ov011_021c9e8c(int unused0) {
    ((void (*)(void))func_ov000_021b18c8)();
}
