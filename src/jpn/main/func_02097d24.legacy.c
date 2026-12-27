extern int FSi_FindPath(void *ctx, int name, int a2, void *out);
extern int func_02097d68(void *self, void *src);

int func_02097d24(void *self, int a1) {
    int buf[4];
    if (FSi_FindPath(self, a1, 0, buf) == 0) {
        return 0;
    }
    return func_02097d68(self, buf);
}
