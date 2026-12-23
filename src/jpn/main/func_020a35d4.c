/* func_020a35d4: double-deref getter — return (*data)->f_8. */

extern char data_021a9818[];

int func_020a35d4(void) {
    char *p = *(char **)data_021a9818;
    return *(int *)(p + 0x8);
}
