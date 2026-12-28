/* Mb_GetGameGroupId: double-deref getter — return (*data)->f_8. */

extern char gMbCommWork[];

int Mb_GetGameGroupId(void) {
    char *p = *(char **)gMbCommWork;
    return *(int *)(p + 0x8);
}
