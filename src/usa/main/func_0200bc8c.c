/* func_0200bc8c: allocate (n*0x38)-byte block via Task_PostLocked,
 * zero via Fill32. Same shape as func_0200bd04 but with a mul
 * instead of lsl (size scale isn't a power of 2).
 */

#include <nitro/mi.h>

extern int  Task_PostLocked(void *arg0, int arg1, int arg2);

void *func_0200bc8c(int n) {
    void *p;
    int size = n * 0x38;
    p = (void *)Task_PostLocked((void *)size, 4, 0);
    if (p) {
        Fill32(0, p, size);
    }
    return p;
}
