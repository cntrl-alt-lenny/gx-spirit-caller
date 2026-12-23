extern int FSi_FindPath(void *self, int a1, int a2, void *buf);
extern int func_02097e5c(void *self, void *buf);

int func_02097e18(void *self, int a1) {
    int buf[4];
    if (FSi_FindPath(self, a1, 0, buf) == 0) {
        return 0;
    }
    return func_02097e5c(self, buf);
}
