/* func_020a5c60: store arg to global, then tail-call func_02094500(0, 0x21c).
 *
 * Note: r0 is preserved across the str so the callee receives the original
 * arg as r0 (= data_021a9844's new value). r1/r2 set to 0/0x21c as constants.
 */

extern int func_02094500(int a, int b, int c);
extern int data_021a9844;

int func_020a5c60(int v) {
    data_021a9844 = v;
    return func_02094500(v, 0, 0x21c);
}
