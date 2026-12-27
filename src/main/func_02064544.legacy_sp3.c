/* func_02064544: calls Gs_GetMilliseconds() into a stack temp, then calls
 * GsHash_FindByCallback(obj->f_c, &func_02064580, &temp). Returns 1 if that
 * call returned 0, else 0.
 */
extern int Gs_GetMilliseconds(void);
extern int GsHash_FindByCallback(int a0, void *fn, void *out);
extern int func_02064580(void *a, int *b);

int func_02064544(char *obj) {
    int local;
    int result;

    local = Gs_GetMilliseconds();
    result = GsHash_FindByCallback(*(int *)(obj + 0xc), (void *)func_02064580, &local);

    return (result == 0) ? 1 : 0;
}
