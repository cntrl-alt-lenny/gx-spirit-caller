/* func_ov002_022b3434: does nothing. The original still makes both tests, without using the result;
 * what they guarded is not in this build. func_ov002_022b303c also passes unkc, which is not used. */
typedef struct {
    int unk0;
    int unk4;
    int unk8;
    int unkc;
} Display;

void func_ov002_022b3434(Display *display, int unused) {
    if (display->unk4 == 0) return;
    if (display->unkc == 0) return;
}
