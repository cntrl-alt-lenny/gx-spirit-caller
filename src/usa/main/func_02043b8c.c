/* func_02043b8c - main - class C
 * arg shuffle + two calls; r6=arg0, r5=arg2, r4=arg3 held across first call
 */
extern int func_02043c54(void *a, void *b, void *c);
extern int func_020a734c(void *a, void *b, void *c); /* memcmp-like */

int func_02043b8c(void *a0, void *a1, void *a2, void *a3)
{
    if (func_02043c54(a1, a2, a3) == 0)
        return 0;
    if (func_020a734c(a0, a3, a2) == 0)
        return 1;
    return 0;
}
