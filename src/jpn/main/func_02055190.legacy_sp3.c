extern int func_02054bf0(int sock, int level, int name, void *val, int len);

int func_02055190(int sock, int size) {
    return func_02054bf0(sock, 0xffff, 0x1002, &size, 4) != -1;
}
