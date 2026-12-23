/* Ov020_LoadQuizIndex: build the file path for entry 0 into a scratch buffer
 * and open it, storing the handle to *out.
 *
 *     mov r4, r0
 *     add r0,sp,#0; mov r1,#0; bl Ov020_MakeQuizPath
 *     add r0,sp,#0; mov r1,#4; mov r2,#0; bl func_02006c0c
 *     str r0, [r4, #0]
 */

extern void Ov020_MakeQuizPath(char *path, int idx);
extern void *func_02006c0c(void *path, int align, int flags);

void Ov020_LoadQuizIndex(int **out) {
    char path[0x40];
    Ov020_MakeQuizPath(path, 0);
    *out = func_02006c0c(path, 4, 0);
}
