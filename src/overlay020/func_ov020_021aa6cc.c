/* func_ov020_021aa6cc: build the file path for entry 0 into a scratch buffer
 * and open it, storing the handle to *out.
 *
 *     mov r4, r0
 *     add r0,sp,#0; mov r1,#0; bl func_ov020_021aa67c
 *     add r0,sp,#0; mov r1,#4; mov r2,#0; bl func_02006c0c
 *     str r0, [r4, #0]
 */

extern void func_ov020_021aa67c(char *path, int idx);
extern void *func_02006c0c(void *path, int align, int flags);

void func_ov020_021aa6cc(int **out) {
    char path[0x40];
    func_ov020_021aa67c(path, 0);
    *out = func_02006c0c(path, 4, 0);
}
