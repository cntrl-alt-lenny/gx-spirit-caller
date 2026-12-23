/* verify - main - class C
 * arg shuffle + two calls; r6=arg0, r5=arg2, r4=arg3 held across first call
 */
#include <runtime/string.h>

extern int func_02043ca4(void *a, void *b, void *c);

int verify(void *a0, void *a1, void *a2, void *a3)
{
    if (func_02043ca4(a1, a2, a3) == 0)
        return 0;
    if (memcmp(a0, a3, a2) == 0)
        return 1;
    return 0;
}
