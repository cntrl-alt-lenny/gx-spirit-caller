/* func_0200c808: lazy-allocate p->f_280[0x80 bytes / 32 ints],
 * then store value at index. Style B epilogue.
 */

#include <nitro/mi.h>

extern int  Task_PostLocked(void *arg0, int arg1, int arg2);

typedef struct {
    char  _pad[0x280];
    int  *f_280;
} state_0200c824_t;

int func_0200c808(state_0200c824_t *p, int idx, int val) {
    if (p->f_280 == 0) {
        p->f_280 = (int *)Task_PostLocked((void *)0x80, 4, 0);
        Fill32(0, p->f_280, 0x80);
    }
    p->f_280[idx] = val;
    return 1;
}
