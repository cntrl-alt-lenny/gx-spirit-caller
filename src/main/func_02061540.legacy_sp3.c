extern void *GsMem_Alloc(void *param1);

int func_02061540(char *s, void *param1) {
    *(void **)s = GsMem_Alloc(param1);
    if (*(void **)s == 0) {
        return 0;
    }
    *(void **)(s + 4) = param1;
    return 1;
}
