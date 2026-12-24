/* func_020644d0: calls Gs_GetMilliseconds() into a stack temp, then calls
 * func_020542c4(obj->f_c, &func_0206450c, &temp). Returns 1 if that
 * call returned 0, else 0.
 */
extern int Gs_GetMilliseconds(void);
extern int func_020542c4(int a0, void *fn, void *out);
extern int func_0206450c(void *a, int *b);

int func_020644d0(char *obj) {
    int local;
    int result;

    local = Gs_GetMilliseconds();
    result = func_020542c4(*(int *)(obj + 0xc), (void *)func_0206450c, &local);

    return (result == 0) ? 1 : 0;
}
