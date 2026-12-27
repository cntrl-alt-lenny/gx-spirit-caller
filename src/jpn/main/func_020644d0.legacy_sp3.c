/* func_020644d0: calls Gs_GetMilliseconds() into a stack temp, then calls
 * GsHash_FindByCallback(obj->f_c, &func_0206450c, &temp). Returns 1 if that
 * call returned 0, else 0.
 */
extern int Gs_GetMilliseconds(void);
extern int GsHash_FindByCallback(int a0, void *fn, void *out);
extern int func_0206450c(void *a, int *b);

int func_020644d0(char *obj) {
    int local;
    int result;

    local = Gs_GetMilliseconds();
    result = GsHash_FindByCallback(*(int *)(obj + 0xc), (void *)func_0206450c, &local);

    return (result == 0) ? 1 : 0;
}
