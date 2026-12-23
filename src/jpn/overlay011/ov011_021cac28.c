/* func_ov011_021cac28: 2-arg thunk with -1 leading arg.
 *
 * mwcc emits -1 via `mvn r0, #0` rather than the `sub r0, r0, #0x39`
 * form used in ov015_021b3f28 — because r0 hasn't been pre-set here,
 * so the mvn-based materialisation is the natural choice.
 */

extern int func_ov011_021caaf8(int tag, int arg);

int func_ov011_021cac28(int arg) {
    return func_ov011_021caaf8(-1, arg);
}
