/* func_ov011_021c9dac: indirect tail-call, sibling of
 * func_ov011_021c9da0 pointing at func_ov000_021b17dc instead.
 *
 *     ldr ip, =func_ov000_021b17dc
 *     bx  ip
 */

extern char func_ov000_021b17dc[];

void func_ov011_021c9dac(int unused0) {
    ((void (*)(void))func_ov000_021b17dc)();
}
