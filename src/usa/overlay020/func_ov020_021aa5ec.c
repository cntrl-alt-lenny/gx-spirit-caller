/* func_ov020_021aa5ec: build the file path for entry 0 into a scratch buffer
 * and open it, storing the handle to *out.
 *
 *     mov r4, r0
 *     add r0,sp,#0; mov r1,#0; bl func_ov020_021aa59c
 *     add r0,sp,#0; mov r1,#4; mov r2,#0; bl func_02006bf0
 *     str r0, [r4, #0]
 */

extern void func_ov020_021aa59c(char *path, int idx);
extern void *func_02006bf0(void *path, int align, int flags);

void func_ov020_021aa5ec(int **out) {
    char path[0x40];
    func_ov020_021aa59c(path, 0);
    *out = func_02006bf0(path, 4, 0);
}
