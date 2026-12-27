extern int SysWork_GetDuelist(void);

int SysWork_GetDuelistThunk(void *p) {
    return SysWork_GetDuelist();
}
