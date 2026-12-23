/* func_ov000_021adbdc: clear a 6144-byte VRAM region at a base chosen by a
 * mode flag. */
extern int  func_0201d530(int a);
extern int  MIi_CpuClearFast(int a, void *b, int c);
extern char data_ov000_021c758c[];
extern char data_ov000_021c75c4[];
int func_ov000_021adbdc(void) {
    char *m = data_ov000_021c75c4;
    int base = *(int *)(data_ov000_021c758c + 668) ? *(int *)(m + 612) : 1184;
    return MIi_CpuClearFast(0, (char *)base + func_0201d530(8), 6144);
}
