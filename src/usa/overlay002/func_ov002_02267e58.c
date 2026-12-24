extern char data_ov002_022d008c[];
extern int Ov002_CanTribute(int a, int b, int c);

int func_ov002_02267e58(int a, int b, int c) {
    int n = b + c;
    if (n <= 4 && a == *(int *)(data_ov002_022d008c + 0xcec)) {
        if (Ov002_CanTribute(a, a, n) != 0 && *(int *)(data_ov002_022d008c + 0xd28) != n) {
            return 0x800;
        }
    }
    return 0;
}
