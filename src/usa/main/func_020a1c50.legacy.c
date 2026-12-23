extern char *data_021a981c;
extern int func_020a08a8(unsigned int x);

int func_020a1c50(unsigned int x) {
    if (data_021a981c && func_020a08a8(x)) {
        char *row = data_021a981c + (x - 1) * 4;
        row = row + 0x1000;
        if (*(int *)(row + 0x4e8) == 7) return 1;
    }
    return 0;
}
