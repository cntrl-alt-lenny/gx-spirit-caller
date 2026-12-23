/* func_0200bd04: allocate (n*8)-byte block via Task_PostLocked,
 * zero it via Fill32 if non-null, return pointer.
 */

#include <nitro/mi.h>

extern int  Task_PostLocked(void *arg0, int arg1, int arg2);

void *func_0200bd04(int n) {
    void *p;
    int size = n << 3;
    p = (void *)Task_PostLocked((void *)size, 4, 0);
    if (p) {
        Fill32(0, p, size);
    }
    return p;
}
