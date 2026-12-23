/* func_0200bcc8: allocate (n*0x18)-byte block via Task_PostLocked,
 * zero via Fill32. Same shape as func_0200bc8c with different
 * struct stride.
 */

extern int  Task_PostLocked(void *arg0, int arg1, int arg2);
extern void Fill32(int v, void *dst, int size);

void *func_0200bcc8(int n) {
    void *p;
    int size = n * 0x18;
    p = (void *)Task_PostLocked((void *)size, 4, 0);
    if (p) {
        Fill32(0, p, size);
    }
    return p;
}
